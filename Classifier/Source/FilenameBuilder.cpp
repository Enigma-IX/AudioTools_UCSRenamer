#include "FilenameBuilder.h"

std::string build_final_filename(
    const std::string& cat_id,
    const std::string& formatted_name,
    const std::string& extension) {
    std::string ext = extension;
    if (ext.empty()) ext = "wav";
    if (ext[0] == '.') ext = ext.substr(1);
    return cat_id + "_" + formatted_name + "." + ext;
}
