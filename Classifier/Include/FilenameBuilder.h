#pragma once

#include <string>

std::string build_final_filename(
    const std::string& cat_id,
    const std::string& formatted_name,
    const std::string& extension);
