#pragma once

#include <optional>
#include <string>

namespace glimmy {

struct SourceFile {
    std::string path;
    std::string content;

    static std::optional<SourceFile> read(const std::string& path);
    std::string line(int row) const;
};

}  // namespace glimmy