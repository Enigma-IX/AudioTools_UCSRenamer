#pragma once

#include <string>

struct LlmResult;
class UcsCatalog;
class EmbeddingIndex;
class SmolLmReranker;

enum class ClassifierMode {
    V1_EmbeddingOnly,
    V2_SlmOnly,
    V3_Hybrid
};

struct ClassifierConfig {
    std::string catalogPath;
    std::string embeddingIndexPath;
    std::string embeddingModelPath;
    std::string slmModelPath;
};

// High-level orchestrator: classify(filename, mode) -> LlmResult
class UcsClassifier {
public:
    explicit UcsClassifier(const ClassifierConfig& config);
    ~UcsClassifier();

    LlmResult Classify(const std::string& rawFilename, ClassifierMode mode);
    bool IsReady(ClassifierMode mode) const;

    // Lookup category/subcategory/explanation by CatID
    bool GetCategoryInfo(const std::string& catId, std::string& category,
                         std::string& subCategory, std::string& explanation) const;

private:
    LlmResult ClassifyV1(const std::string& rawFilename);
    LlmResult ClassifyV2(const std::string& rawFilename);
    LlmResult ClassifyV3(const std::string& rawFilename);

    ClassifierConfig m_Config;
    UcsCatalog* m_Catalog = nullptr;
    EmbeddingIndex* m_EmbeddingIndex = nullptr;
    SmolLmReranker* m_Reranker = nullptr;
};
