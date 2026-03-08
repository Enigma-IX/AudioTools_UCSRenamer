#pragma once

#include <string>

// Normalizes raw filenames for embedding/LLM processing.
// - Strips extension
// - Lowercase for consistency
// - Optional cleanup of prefixes (a_, 01_, etc.)
// - Replaces punctuation with spaces, collapses whitespace
class FilenameNormalizer {
public:
    static std::string Normalize(const std::string& rawFilename);
    static std::string GetExtension(const std::string& rawFilename);
};
