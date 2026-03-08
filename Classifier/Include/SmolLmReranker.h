#pragma once

#include <string>
#include <vector>
#include <optional>

struct LlmResult;

// V2: SLM-only - prompt with category list, output CatID + FormattedName
// V3: Hybrid - prompt with top-K candidates, output CatID + FormattedName
class SmolLmReranker {
public:
    ~SmolLmReranker();
    bool Load(const std::string& modelPath);
    void Unload();
    bool IsLoaded() const { return m_Loaded; }

    // V2: allCategories = list of "CatID - label" strings (may be pre-filtered)
    std::optional<LlmResult> RankFromCategories(
        const std::string& normalizedFilename,
        const std::vector<std::string>& allCategories);

    // V3: candidates from embedding retrieval
    struct Candidate {
        std::string catId;
        std::string label;
    };
    std::optional<LlmResult> RankFromCandidates(
        const std::string& normalizedFilename,
        const std::vector<Candidate>& candidates);

private:
    std::optional<LlmResult> RunInference(const std::string& prompt);
    void* m_Model = nullptr;
    void* m_Context = nullptr;
    bool m_Loaded = false;
};
