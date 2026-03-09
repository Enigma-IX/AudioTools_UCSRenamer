#include "EmbeddingIndex.h"
#include "UcsCatalog.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <cstring>

#ifdef UCS_USE_LLAMA
#include "llama.h"
#include "LlamaEmbedding.h"
#endif

namespace {

struct IndexHeader {
    uint32_t numCategories;
    uint32_t dim;
    uint32_t magic;
};
constexpr uint32_t INDEX_MAGIC = 0x55435349; // "UCSI"

} // namespace

bool EmbeddingIndex::Load(const std::string& indexPath) {
    std::ifstream file(indexPath, std::ios::binary);
    if (!file) return false;

    IndexHeader hdr;
    file.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    if (!file || hdr.magic != INDEX_MAGIC || hdr.dim != EMBEDDING_DIM) return false;

    m_CatIds.resize(hdr.numCategories);
    m_Labels.resize(hdr.numCategories);
    m_Embeddings.resize(hdr.numCategories * hdr.dim);

    char bufCatId[32];
    char bufLabel[128];
    for (uint32_t i = 0; i < hdr.numCategories; ++i) {
        file.read(bufCatId, 32);
        file.read(bufLabel, 128);
        bufCatId[31] = bufLabel[127] = '\0';
        m_CatIds[i] = bufCatId;
        m_Labels[i] = bufLabel;
    }
    file.read(reinterpret_cast<char*>(m_Embeddings.data()), hdr.numCategories * hdr.dim * sizeof(float));
    if (!file) return false;

    m_Loaded = true;
    return true;
}

bool EmbeddingIndex::UnloadEmbeddingModel() {
#ifdef UCS_USE_LLAMA
    if (m_Context) {
        llama_free((llama_context*)m_Context);
        m_Context = nullptr;
    }
    if (m_Model) {
        llama_model_free((llama_model*)m_Model);
        m_Model = nullptr;
    }
    m_EmbeddingModelLoaded = false;
#endif
    return true;
}

bool EmbeddingIndex::LoadEmbeddingModel(const std::string& modelPath) {
#ifdef UCS_USE_LLAMA
    if (modelPath.empty()) return false;
    UnloadEmbeddingModel();

    llama_backend_init();
    llama_model_params mparams = llama_model_default_params();
    mparams.n_gpu_layers = -1;
    llama_model* model = llama_model_load_from_file(modelPath.c_str(), mparams);
    if (!model) return false;

    llama_context_params cparams = llama_context_default_params();
    cparams.embeddings = true;
    cparams.pooling_type = LLAMA_POOLING_TYPE_MEAN;
    cparams.n_ctx = 512;
    cparams.n_batch = 512;

    llama_context* ctx = llama_init_from_model(model, cparams);
    if (!ctx) {
        llama_model_free(model);
        return false;
    }

    m_Model = model;
    m_Context = ctx;
    m_EmbeddingModelLoaded = true;
    return true;
#else
    (void)modelPath;
    return false;
#endif
}

bool EmbeddingIndex::BuildFromCsv(const std::string& csvPath, const std::string& outputPath,
                                  const std::string& embeddingModelPath) {
    UcsCatalog catalog;
    if (!catalog.LoadFromCsv(csvPath)) return false;

    const auto& cats = catalog.GetCategories();
    const uint32_t dim = EMBEDDING_DIM;
    const uint32_t n = static_cast<uint32_t>(cats.size());

#ifdef UCS_USE_LLAMA
    bool useRealEmbedding = !embeddingModelPath.empty() && LoadEmbeddingModel(embeddingModelPath);
    const struct llama_vocab* vocab = useRealEmbedding ? llama_model_get_vocab((llama_model*)m_Model) : nullptr;
#endif

    std::ofstream file(outputPath, std::ios::binary);
    if (!file) return false;

    IndexHeader hdr;
    hdr.numCategories = n;
    hdr.dim = dim;
    hdr.magic = INDEX_MAGIC;
    file.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));

    std::vector<float> vec(dim, 0.0f);
    for (const auto& cat : cats) {
        char bufCatId[32] = {};
        char bufLabel[128] = {};
        strncpy(bufCatId, cat.catId.c_str(), 31);
        strncpy(bufLabel, (cat.category + "-" + cat.subCategory).c_str(), 127);
        file.write(bufCatId, 32);
        file.write(bufLabel, 128);

#ifdef UCS_USE_LLAMA
        if (useRealEmbedding && vocab) {
            std::string text = cat.ToEmbeddingText();
            if (llama_embed_text((llama_model*)m_Model, (llama_context*)m_Context,
                                 vocab, text.c_str(), vec.data(), (int)dim)) {
                file.write(reinterpret_cast<const char*>(vec.data()), dim * sizeof(float));
                continue;
            }
        }
#endif
        // Fallback: hash-based pseudo-embedding
        std::string text = cat.ToEmbeddingText();
        size_t h = 0;
        for (char c : text) h = h * 31 + static_cast<unsigned char>(c);
        for (uint32_t d = 0; d < dim; ++d) {
            vec[d] = std::sin(static_cast<float>(h + d) * 0.1f) * 0.1f;
        }
        float norm = 0;
        for (float v : vec) norm += v * v;
        norm = std::sqrt(norm);
        if (norm > 1e-6f) {
            for (float& v : vec) v /= norm;
        }
        file.write(reinterpret_cast<const char*>(vec.data()), dim * sizeof(float));
    }

#ifdef UCS_USE_LLAMA
    if (useRealEmbedding) UnloadEmbeddingModel();
#endif
    return true;
}

bool EmbeddingIndex::EmbedText(const std::string& text, float* out) {
#ifdef UCS_USE_LLAMA
    if (m_EmbeddingModelLoaded && m_Model && m_Context) {
        const llama_vocab* vocab = llama_model_get_vocab((llama_model*)m_Model);
        return llama_embed_text((llama_model*)m_Model, (llama_context*)m_Context,
                               vocab, text.c_str(), out, (int)EMBEDDING_DIM);
    }
#endif
    // Fallback: hash-based pseudo-embedding
    size_t h = 0;
    for (char c : text) h = (h * 31 + static_cast<unsigned char>(c)) & 0xFFFFFFFFu;
    for (size_t d = 0; d < EMBEDDING_DIM; ++d) {
        out[d] = std::sin(static_cast<float>(h + d) * 0.1f) * 0.1f;
    }
    float norm = 0;
    for (size_t d = 0; d < EMBEDDING_DIM; ++d) norm += out[d] * out[d];
    norm = std::sqrt(norm);
    if (norm > 1e-6f) {
        for (size_t d = 0; d < EMBEDDING_DIM; ++d) out[d] /= norm;
    }
    return true;
}

float EmbeddingIndex::CosineSimilarity(const float* a, const float* b, size_t dim) {
    float dot = 0, na = 0, nb = 0;
    for (size_t i = 0; i < dim; ++i) {
        dot += a[i] * b[i];
        na += a[i] * a[i];
        nb += b[i] * b[i];
    }
    float denom = std::sqrt(na) * std::sqrt(nb);
    return denom < 1e-9f ? 0.0f : dot / denom;
}

std::string EmbeddingIndex::FindNearest(const std::string& text) {
    if (!m_Loaded) return "";

    float query[EMBEDDING_DIM];
    if (!EmbedText(text, query)) return m_CatIds.empty() ? "" : m_CatIds[0];

    int best = -1;
    float bestSim = -2.0f;
    for (size_t i = 0; i < m_CatIds.size(); ++i) {
        float sim = CosineSimilarity(query, m_Embeddings.data() + i * EMBEDDING_DIM, EMBEDDING_DIM);
        if (sim > bestSim) {
            bestSim = sim;
            best = static_cast<int>(i);
        }
    }
    return best >= 0 ? m_CatIds[static_cast<size_t>(best)] : "";
}

std::vector<EmbeddingIndex::Candidate> EmbeddingIndex::FindTopK(const std::string& text, int k) {
    std::vector<Candidate> result;
    if (!m_Loaded) return result;

    float query[EMBEDDING_DIM];
    if (!EmbedText(text, query)) return result;

    std::vector<std::pair<float, size_t>> scores(m_CatIds.size());
    for (size_t i = 0; i < m_CatIds.size(); ++i) {
        scores[i] = { CosineSimilarity(query, m_Embeddings.data() + i * EMBEDDING_DIM, EMBEDDING_DIM), i };
    }
    std::partial_sort(scores.begin(), scores.begin() + std::min(static_cast<size_t>(k), scores.size()),
                      scores.end(), [](const auto& a, const auto& b) { return a.first > b.first; });

    for (int i = 0; i < k && i < static_cast<int>(scores.size()); ++i) {
        size_t idx = scores[i].second;
        result.push_back({ m_CatIds[idx], m_Labels[idx] });
    }
    return result;
}
