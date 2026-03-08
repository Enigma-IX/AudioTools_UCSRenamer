#include "FilenameNormalizer.h"
#include <algorithm>
#include <cctype>
#include <sstream>

std::string FilenameNormalizer::Normalize(const std::string& rawFilename) {
    std::string noExt = rawFilename;
    size_t dot = noExt.rfind('.');
    if (dot != std::string::npos) {
        noExt = noExt.substr(0, dot);
    }

    std::string result;
    for (size_t i = 0; i < noExt.size(); ++i) {
        char c = noExt[i];
        if (std::isalnum(static_cast<unsigned char>(c))) {
            result += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        } else if (c == '_' || c == '-' || c == ' ') {
            if (!result.empty() && result.back() != ' ') result += ' ';
        }
        // Skip other punctuation
    }

    // Collapse multiple spaces
    std::string collapsed;
    bool inSpace = false;
    for (char c : result) {
        if (c == ' ') {
            if (!inSpace) { collapsed += c; inSpace = true; }
        } else {
            collapsed += c; inSpace = false;
        }
    }
    result = collapsed;

    // Trim
    size_t start = result.find_first_not_of(' ');
    size_t end = result.find_last_not_of(' ');
    if (start == std::string::npos) return "";
    result = result.substr(start, end - start + 1);

    // Optional: remove common prefixes like "a_", "01_"
    if (result.size() >= 2 && result[0] == 'a' && result[1] == ' ') {
        result = result.substr(2);
        start = result.find_first_not_of(' ');
        if (start != std::string::npos) result = result.substr(start);
    }
    if (result.size() >= 3 && std::isdigit(result[0]) && std::isdigit(result[1]) && result[2] == ' ') {
        result = result.substr(3);
        start = result.find_first_not_of(' ');
        if (start != std::string::npos) result = result.substr(start);
    }

    return result;
}

std::string FilenameNormalizer::GetExtension(const std::string& rawFilename) {
    size_t dot = rawFilename.rfind('.');
    if (dot == std::string::npos) return "wav"; // default
    return rawFilename.substr(dot + 1);
}
