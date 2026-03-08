#include "LlmOutputParser.h"
#include <regex>
#include <algorithm>
#include <cctype>

std::optional<LlmResult> parse_llm_output(const std::string& llmOutput) {
    // Match: CatID: ANMLAmph, FormatedName: Random_Frog_In_Water
    // Capture FormatedName until newline to avoid trailing LLM text
    std::regex re(R"(CatID:\s*(\w+)\s*,\s*FormatedName:\s*([^\n\r]*))", std::regex::icase);
    std::smatch match;
    if (!std::regex_search(llmOutput, match, re)) return std::nullopt;

    LlmResult result;
    result.cat_id = match[1].str();
    result.formatted_name = match[2].str();

    // Trim formatted_name
    size_t start = result.formatted_name.find_first_not_of(" \t\r\n");
    size_t end = result.formatted_name.find_last_not_of(" \t\r\n");
    if (start != std::string::npos && end != std::string::npos) {
        result.formatted_name = result.formatted_name.substr(start, end - start + 1);
    }

    // Sanitize formatted_name: alphanumeric and underscores only
    std::string sanitized;
    for (char c : result.formatted_name) {
        if (std::isalnum(static_cast<unsigned char>(c)) || c == '_') {
            sanitized += c;
        } else if (c == ' ') {
            sanitized += '_';
        }
    }
    if (!sanitized.empty()) result.formatted_name = sanitized;

    return result;
}
