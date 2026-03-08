#pragma once

#include <string>
#include <vector>
#include <cstddef>

struct UcsCategory;

// Loads ucs_embeddings.bin, embeds text, returns nearest or top-K CatIDs.
// Used by V1 (nearest) and V3 (top-K).
class EmbeddingIndex {
public:
    static constexpr size_t EMBEDDING_DIM = 384;

    bool Load(const std::string& indexPath);
    bool LoadEmbeddingModel(const std::string& modelPath);
    bool BuildFromCsv(const std::string& csvPath, const std::string& outputPath,
                     const std::string& embeddingModelPath);
    bool IsLoaded() const { return m_Loaded; }
    bool HasEmbeddingModel() const { return m_EmbeddingModelLoaded; }

    // V1: returns single nearest CatID
    std::string FindNearest(const std::string& text);

    // V3: returns top-K CatIDs with labels for reranker prompt
    struct Candidate {
        std::string catId;
        std::string label;
    };
    std::vector<Candidate> FindTopK(const std::string& text, int k = 15);

private:
    bool EmbedText(const std::string& text, float* out);
    float CosineSimilarity(const float* a, const float* b, size_t dim);
    void UnloadEmbeddingModel();

    void* m_Model = nullptr;
    void* m_Context = nullptr;
    std::vector<float> m_Embeddings;
    std::vector<std::string> m_CatIds;
    std::vector<std::string> m_Labels;
    bool m_Loaded = false;
    bool m_EmbeddingModelLoaded = false;
};
