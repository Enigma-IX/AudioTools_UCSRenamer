#ifdef UCS_USE_LLAMA

#include "llama.h"
#include <vector>
#include <cstring>
#include <cmath>

namespace {

struct BatchGuard {
    llama_batch batch;
    BatchGuard() : batch{} {}
    ~BatchGuard() {
        if (batch.token) free(batch.token);
        if (batch.pos) free(batch.pos);
        if (batch.n_seq_id) free(batch.n_seq_id);
        if (batch.seq_id) {
            for (int32_t i = 0; batch.seq_id[i] != nullptr; ++i)
                free(batch.seq_id[i]);
            free(batch.seq_id);
        }
        if (batch.logits) free(batch.logits);
    }
    bool init(int32_t n_tokens, int32_t n_seq_max) {
        batch.n_tokens = 0;
        batch.token = (llama_token*)malloc(sizeof(llama_token) * n_tokens);
        batch.pos = (llama_pos*)malloc(sizeof(llama_pos) * n_tokens);
        batch.n_seq_id = (int32_t*)malloc(sizeof(int32_t) * n_tokens);
        batch.seq_id = (llama_seq_id**)malloc(sizeof(llama_seq_id*) * (n_tokens + 1));
        if (!batch.token || !batch.pos || !batch.n_seq_id || !batch.seq_id) return false;
        for (int i = 0; i < n_tokens; ++i) {
            batch.seq_id[i] = (llama_seq_id*)malloc(sizeof(llama_seq_id) * n_seq_max);
            if (!batch.seq_id[i]) return false;
        }
        batch.seq_id[n_tokens] = nullptr;
        batch.logits = (int8_t*)malloc(sizeof(int8_t) * n_tokens);
        batch.embd = nullptr;
        return batch.logits != nullptr;
    }
};

} // namespace

bool llama_embed_text(struct llama_model* model, struct llama_context* ctx,
                     const struct llama_vocab* vocab, const char* text,
                     float* out, int n_embd) {
    const int n_tokens_max = 512;
    std::vector<llama_token> tokens(n_tokens_max);

    int n_tok = llama_tokenize(vocab, text, (int)strlen(text),
                              tokens.data(), n_tokens_max, true, false);
    if (n_tok < 0) {
        n_tok = -n_tok;
        if (n_tok > n_tokens_max) return false;
        n_tok = llama_tokenize(vocab, text, (int)strlen(text),
                              tokens.data(), n_tok, true, false);
    }
    if (n_tok <= 0) return false;

    BatchGuard bg;
    if (!bg.init(n_tok, 1)) return false;

    for (int i = 0; i < n_tok; ++i) {
        bg.batch.token[i] = tokens[i];
        bg.batch.pos[i] = i;
        bg.batch.n_seq_id[i] = 1;
        bg.batch.seq_id[i][0] = 0;
        bg.batch.logits[i] = (i == n_tok - 1) ? 1 : 0;
    }
    bg.batch.n_tokens = n_tok;

    llama_memory_clear(llama_get_memory(ctx), true);
    if (llama_decode(ctx, bg.batch) < 0) return false;

    const float* emb = llama_get_embeddings_seq(ctx, 0);
    if (!emb) return false;

    float norm = 0;
    for (int i = 0; i < n_embd; ++i) {
        out[i] = emb[i];
        norm += emb[i] * emb[i];
    }
    norm = std::sqrt(norm);
    if (norm > 1e-9f) {
        for (int i = 0; i < n_embd; ++i) out[i] /= norm;
    }
    return true;
}

#endif
