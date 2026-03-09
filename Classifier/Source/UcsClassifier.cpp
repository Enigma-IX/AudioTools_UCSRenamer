#include "UcsClassifier.h"
#include "UcsCatalog.h"
#include "FilenameNormalizer.h"
#include "FilenameBuilder.h"
#include "FormattedNameHeuristic.h"
#include "LlmOutputParser.h"
#include "EmbeddingIndex.h"
#include "SmolLmReranker.h"
#include <memory>
#include <algorithm>

UcsClassifier::UcsClassifier(const ClassifierConfig& config)
    : m_Config(config) {
    m_Catalog = new UcsCatalog();
    m_EmbeddingIndex = new EmbeddingIndex();
    m_Reranker = new SmolLmReranker();

    m_Catalog->LoadFromCsv(config.catalogPath);
    m_EmbeddingIndex->Load(config.embeddingIndexPath);
    if (!config.embeddingModelPath.empty()) {
        m_EmbeddingIndex->LoadEmbeddingModel(config.embeddingModelPath);
    }
    m_Reranker->Load(config.slmModelPath);
}

UcsClassifier::~UcsClassifier() {
    delete m_Reranker;
    delete m_EmbeddingIndex;
    delete m_Catalog;
}

bool UcsClassifier::IsReady(ClassifierMode mode) const {
    auto* cat = m_Catalog;
    if (!cat->IsLoaded()) return false;

    switch (mode) {
    case ClassifierMode::V1_EmbeddingOnly:
        return m_EmbeddingIndex->IsLoaded();
    case ClassifierMode::V2_SlmOnly:
        return m_Reranker->IsLoaded();
    case ClassifierMode::V3_Hybrid:
        return m_EmbeddingIndex->IsLoaded() && m_Reranker->IsLoaded();
    }
    return false;
}

LlmResult UcsClassifier::Classify(const std::string& rawFilename, ClassifierMode mode) {
    switch (mode) {
    case ClassifierMode::V1_EmbeddingOnly: return ClassifyV1(rawFilename);
    case ClassifierMode::V2_SlmOnly: return ClassifyV2(rawFilename);
    case ClassifierMode::V3_Hybrid: return ClassifyV3(rawFilename);
    }
    return {};
}

LlmResult UcsClassifier::ClassifyV1(const std::string& rawFilename) {
    auto* cat = m_Catalog;
    auto* idx = m_EmbeddingIndex;

    std::string norm = FilenameNormalizer::Normalize(rawFilename);
    std::string ext = FilenameNormalizer::GetExtension(rawFilename);

    LlmResult result;
    result.cat_id = idx->FindNearest(norm);
    result.formatted_name = format_name_heuristic(norm);

    if (result.cat_id.empty() && cat->IsLoaded()) {
        result.cat_id = cat->GetCategories()[0].catId;
    }

    return result;
}

LlmResult UcsClassifier::ClassifyV2(const std::string& rawFilename) {
    auto* cat = m_Catalog;
    auto* reranker = m_Reranker;

    std::string norm = FilenameNormalizer::Normalize(rawFilename);

    std::vector<std::string> categories;
    for (const auto& c : cat->GetCategories()) {
        categories.push_back(c.catId + " - " + c.category + "-" + c.subCategory);
        if (categories.size() >= 100) break; // Limit for context
    }

    auto opt = reranker->RankFromCategories(norm, categories);
    if (opt && opt->IsValid()) return *opt;

    // Fallback: V1-style
    LlmResult fallback;
    fallback.cat_id = cat->GetCategories()[0].catId;
    fallback.formatted_name = format_name_heuristic(norm);
    return fallback;
}

bool UcsClassifier::GetCategoryInfo(const std::string& catId, std::string& category,
                                   std::string& subCategory, std::string& explanation) const {
    auto opt = m_Catalog->FindByCatId(catId);
    if (!opt) return false;
    category = opt->category;
    subCategory = opt->subCategory;
    explanation = opt->explanation;
    return true;
}

LlmResult UcsClassifier::ClassifyV3(const std::string& rawFilename) {
    auto* cat = m_Catalog;
    auto* idx = m_EmbeddingIndex;
    auto* reranker = m_Reranker;

    std::string norm = FilenameNormalizer::Normalize(rawFilename);

    auto candidates = idx->FindTopK(norm, 15);
    
    std::vector<SmolLmReranker::Candidate> slmCandidates;
    slmCandidates.reserve(candidates.size());
    for (const auto& c : candidates) {
        slmCandidates.push_back({c.catId, c.label});
    }
    auto opt = reranker->RankFromCandidates(norm, slmCandidates);

    if (opt && opt->IsValid()) return *opt;

    // Fallback: use top-1 from retrieval
    LlmResult fallback;
    fallback.cat_id = candidates.empty() ? (cat->GetCategories().empty() ? "" : cat->GetCategories()[0].catId) : candidates[0].catId;
    fallback.formatted_name = format_name_heuristic(norm);
    return fallback;
}
