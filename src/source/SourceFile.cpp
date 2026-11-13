#include "SourceFile.h"

#include <fstream>
#include <sstream>
#include <string_view>


namespace glimmy {

std::optional<SourceFile> SourceFile::read(const std::string& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return std::nullopt;

    std::stringstream buffer;
    buffer << input.rdbuf();    // mort.png
    return SourceFile{path, buffer.str()};
}


std::string SourceFile::line(int row) const {
    std::string_view rest = content;

    for (int current = 1; current < row; current++) {
        const std::size_t newline = rest.find('\n');
        if (newline == std::string_view::npos) return "";

        rest.remove_prefix(newline + 1);
    }

    std::string_view text = rest.substr(0, rest.find('\n'));
    if (!text.empty() && text.back() == '\r') text.remove_suffix(1);
    
    return std::string(text);
}

}  // namespace glimmy