#pragma once

#include <string>

// V1: rules-based FormattedName from normalized filename.
// - Underscores between words
// - Capitalize each word
// - Alphanumeric only
// - Remove filler words (a, the, in, from, etc.)
std::string format_name_heuristic(const std::string& normalizedFilename);
