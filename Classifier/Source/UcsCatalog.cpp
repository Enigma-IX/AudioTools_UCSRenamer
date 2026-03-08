#include "UcsCatalog.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

static std::vector<std::string> parseCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (inQuotes) {
            field += c;
        } else if (c == ',') {
            fields.push_back(field);
            field.clear();
        } else {
            field += c;
        }
    }
    fields.push_back(field);
    return fields;
}

static std::string trim(const std::string& s) {
    auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::string UcsCategory::ToEmbeddingText() const {
    std::string label = category + "-" + subCategory;
    std::string text = catId + " - " + label + ": " + explanation;
    if (!synonyms.empty()) {
        text += ". Synonyms: ";
        std::string truncated = synonyms.size() > 200 ? synonyms.substr(0, 200) + "..." : synonyms;
        text += truncated;
    }
    return text;
}

bool UcsCatalog::LoadFromCsv(const std::string& csvPath) {
    m_Categories.clear();
    std::ifstream file(csvPath);
    if (!file.is_open()) return false;

    std::string line;
    int rowNum = 0;
    while (std::getline(file, line)) {
        rowNum++;
        if (rowNum <= 4) continue; // Skip metadata and header row

        auto fields = parseCsvLine(line);
        if (fields.size() < 6) continue;

        UcsCategory cat;
        cat.category = trim(fields[0]);
        cat.subCategory = trim(fields[1]);
        cat.catId = trim(fields[2]);
        cat.catShort = trim(fields[3]);
        cat.explanation = trim(fields[4]);
        cat.synonyms = trim(fields[5]);

        if (cat.catId.empty()) continue;
        m_Categories.push_back(std::move(cat));
    }
    return !m_Categories.empty();
}

std::optional<UcsCategory> UcsCatalog::FindByCatId(const std::string& catId) const {
    for (const auto& cat : m_Categories) {
        if (cat.catId == catId) return cat;
    }
    return std::nullopt;
}
