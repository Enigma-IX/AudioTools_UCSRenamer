#include "SmolLmReranker.h"
#include "LlmOutputParser.h"
#include <sstream>
#include <cstring>
#include <cmath>

#ifdef UCS_USE_LLAMA
#include "llama.h"
#endif

namespace {

struct SlmBatchGuard {
#ifdef UCS_USE_LLAMA
    llama_batch batch{};
    int32_t n_seq_allocated = 0;

    ~SlmBatchGuard() {
        if (batch.seq_id && n_seq_allocated > 0) {
            for (int32_t i = 0; i < n_seq_allocated; ++i) {
                if (batch.seq_id[i]) free(batch.seq_id[i]);
            }
        }
        if (batch.token) { free(batch.token); batch.token = nullptr; }
        if (batch.pos) { free(batch.pos); batch.pos = nullptr; }
        if (batch.n_seq_id) { free(batch.n_seq_id); batch.n_seq_id = nullptr; }
        if (batch.seq_id) { free(batch.seq_id); batch.seq_id = nullptr; }
        if (batch.logits) { free(batch.logits); batch.logits = nullptr; }
    }

    bool init(int32_t n_tokens, int32_t n_seq_max) {
        batch.n_tokens = 0;
        n_seq_allocated = 0;
        batch.token = (llama_token*)malloc(sizeof(llama_token) * n_tokens);
        batch.pos = (llama_pos*)malloc(sizeof(llama_pos) * n_tokens);
        batch.n_seq_id = (int32_t*)malloc(sizeof(int32_t) * n_tokens);
        batch.seq_id = (llama_seq_id**)malloc(sizeof(llama_seq_id*) * (n_tokens + 1));
        if (!batch.token || !batch.pos || !batch.n_seq_id || !batch.seq_id) return false;
        for (int i = 0; i < n_tokens; ++i) {
            batch.seq_id[i] = (llama_seq_id*)malloc(sizeof(llama_seq_id) * n_seq_max);
            if (!batch.seq_id[i]) return false;
            n_seq_allocated++;
        }
        batch.seq_id[n_tokens] = nullptr;
        batch.logits = (int8_t*)malloc(sizeof(int8_t) * n_tokens);
        return batch.logits != nullptr;
    }
#endif
};

} // namespace

SmolLmReranker::~SmolLmReranker() {
#ifdef UCS_USE_LLAMA
    Unload();
#endif
}

void SmolLmReranker::Unload() {
#ifdef UCS_USE_LLAMA
    if (m_Context) {
        llama_free((llama_context*)m_Context);
        m_Context = nullptr;
    }
    if (m_Model) {
        llama_model_free((llama_model*)m_Model);
        m_Model = nullptr;
    }
    m_Loaded = false;
#endif
}

bool SmolLmReranker::Load(const std::string& modelPath) {
#ifdef UCS_USE_LLAMA
    if (modelPath.empty()) return false;
    Unload();

    llama_backend_init();
    llama_model_params mparams = llama_model_default_params();
    mparams.n_gpu_layers = -1;
    llama_model* model = llama_model_load_from_file(modelPath.c_str(), mparams);
    if (!model) return false;

    llama_context_params cparams = llama_context_default_params();
    cparams.embeddings = false;
    cparams.n_ctx = 4096;
    cparams.n_batch = 2048;

    llama_context* ctx = llama_init_from_model(model, cparams);
    if (!ctx) {
        llama_model_free(model);
        return false;
    }

    m_Model = model;
    m_Context = ctx;
    m_Loaded = true;
    return true;
#else
    (void)modelPath;
    m_Loaded = false;
    return false;
#endif
}

std::string buildPromptV2(const std::string& filename, const std::vector<std::string>& categories) {
    std::ostringstream oss;
    oss << "You are a strict classifier and filename formatter.\n";
    oss << "Input filename: " << filename << "\n";
    oss << "Candidate categories:\n";
    for (const auto& c : categories) {
        oss << c << "\n";
    }
    oss << "Task: Return the best CatID and a formatted filename.\n";
    oss << "Output format strictly: CatID: <ID>, FormatedName: <Name>\n";
    return oss.str();
}

std::string buildPromptV3(const std::string& filename, const std::vector<SmolLmReranker::Candidate>& candidates) {
    std::ostringstream oss;
    oss << "You are a strict classifier and filename formatter.\n";
    oss << "Input filename: " << filename << "\n";
    oss << "Candidate categories:\n";
    for (const auto& c : candidates) {
        oss << c.catId << " - " << c.label << "\n";
    }
    oss << "Task: Return the best CatID and a formatted filename.\n";
    oss << "Output format strictly: CatID: <ID>, FormatedName: <Name>\n";
    return oss.str();
}

std::optional<LlmResult> SmolLmReranker::RunInference(const std::string& prompt) {
#ifdef UCS_USE_LLAMA
    if (!m_Loaded || !m_Model || !m_Context) return std::nullopt;

    const llama_model* model = (const llama_model*)m_Model;
    llama_context* ctx = (llama_context*)m_Context;
    const llama_vocab* vocab = llama_model_get_vocab(model);
    if (!vocab) return std::nullopt;

    const int n_vocab = llama_vocab_n_tokens(vocab);
    const int n_ctx = llama_n_ctx(ctx);
    const llama_token eos_token = llama_token_eos(vocab);

    std::vector<llama_token> tokens(std::min(512, n_ctx - 64));
    int n_tok = llama_tokenize(vocab, prompt.c_str(), (int)prompt.size(),
                              tokens.data(), (int)tokens.size(), true, false);
    if (n_tok < 0) {
        n_tok = -n_tok;
        if (n_tok > (int)tokens.size()) tokens.resize(n_tok);
        n_tok = llama_tokenize(vocab, prompt.c_str(), (int)prompt.size(),
                              tokens.data(), n_tok, true, false);
    }
    if (n_tok <= 0) return std::nullopt;

    tokens.resize(n_tok);

    llama_memory_clear(llama_get_memory(ctx), true);

    int n_past = 0;
    const int max_gen = 256;
    std::string output;

    auto decode_batch = [&](const llama_token* toks, int count) -> bool {
        if (count <= 0) return true;
        SlmBatchGuard bg;
        if (!bg.init(count, 1)) return false;
        for (int i = 0; i < count; ++i) {
            bg.batch.token[i] = toks[i];
            bg.batch.pos[i] = n_past + i;
            bg.batch.n_seq_id[i] = 1;
            bg.batch.seq_id[i][0] = 0;
            bg.batch.logits[i] = (i == count - 1) ? 1 : 0;
        }
        bg.batch.n_tokens = count;
        if (llama_decode(ctx, bg.batch) < 0) return false;
        n_past += count;
        return true;
    };

    if (!decode_batch(tokens.data(), n_tok)) return std::nullopt;

    for (int g = 0; g < max_gen; ++g) {
        float* logits = llama_get_logits(ctx);
        if (!logits) break;

        llama_token next = eos_token;
        float best = -1e9f;
        for (int i = 0; i < n_vocab; ++i) {
            if (logits[i] > best) {
                best = logits[i];
                next = (llama_token)i;
            }
        }

        if (next == eos_token) break;

        char buf[64];
        int len = llama_token_to_piece(vocab, next, buf, (int32_t)sizeof(buf), 0, false);
        if (len > 0 && len < (int)sizeof(buf)) {
            buf[len] = '\0';
            output += buf;
        }

        if (!decode_batch(&next, 1)) break;
    }

    auto parsed = parse_llm_output(output);
    if (parsed && parsed->IsValid()) return parsed;

    return std::nullopt;
#else
    (void)prompt;
    return std::nullopt;
#endif
}

std::optional<LlmResult> SmolLmReranker::RankFromCategories(
    const std::string& normalizedFilename,
    const std::vector<std::string>& allCategories) {
    if (!m_Loaded) return std::nullopt;

    std::string prompt = buildPromptV2(normalizedFilename, allCategories);
    return RunInference(prompt);
}

std::optional<LlmResult> SmolLmReranker::RankFromCandidates(
    const std::string& normalizedFilename,
    const std::vector<Candidate>& candidates) {
    if (!m_Loaded) return std::nullopt;

    std::string prompt = buildPromptV3(normalizedFilename, candidates);
    return RunInference(prompt);
}
