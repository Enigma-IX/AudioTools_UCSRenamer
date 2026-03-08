#pragma once

#include <string>
#include <vector>
#include <optional>

struct UcsCategory {
    std::string category;
    std::string subCategory;
    std::string catId;
    std::string catShort;
    std::string explanation;
    std::string synonyms;

    // Text representation for embedding: CatID - Category-SubCategory: Explanation. Synonyms: ...
    std::string ToEmbeddingText() const;
};

class UcsCatalog {
public:
    bool LoadFromCsv(const std::string& csvPath);
    const std::vector<UcsCategory>& GetCategories() const { return m_Categories; }
    std::optional<UcsCategory> FindByCatId(const std::string& catId) const;
    bool IsLoaded() const { return !m_Categories.empty(); }

private:
    std::vector<UcsCategory> m_Categories;
};
