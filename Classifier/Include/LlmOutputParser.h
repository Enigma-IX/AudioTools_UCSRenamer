#pragma once

#include <string>
#include <optional>

struct LlmResult {
    std::string cat_id;
    std::string formatted_name;

    bool IsValid() const { return !cat_id.empty() && !formatted_name.empty(); }
};

// Parses LLM output: "CatID: ANMLAmph, FormatedName: Random_Frog_In_Water"
std::optional<LlmResult> parse_llm_output(const std::string& llmOutput);
