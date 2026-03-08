#include "FormattedNameHeuristic.h"
#include <sstream>
#include <cctype>
#include <unordered_set>

static const std::unordered_set<std::string> FILLER_WORDS = {
    "a", "an", "the", "in", "on", "at", "from", "to", "for", "of", "and", "or", "but"
};

std::string format_name_heuristic(const std::string& normalizedFilename) {
    std::istringstream iss(normalizedFilename);
    std::string word;
    std::vector<std::string> words;

    while (iss >> word) {
        std::string cleaned;
        for (char c : word) {
            if (std::isalnum(static_cast<unsigned char>(c))) {
                cleaned += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            }
        }
        if (cleaned.empty()) continue;
        if (FILLER_WORDS.count(cleaned)) continue;
        words.push_back(cleaned);
    }

    std::string result;
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) result += '_';
        std::string& w = words[i];
        if (!w.empty()) w[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(w[0])));
        result += w;
    }
    return result.empty() ? "Sound" : result;
}
