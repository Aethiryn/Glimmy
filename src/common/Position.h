#pragma once

#include <cstddef>

namespace glimmy {

struct Position {
    int row = 1;
    int column = 1;
    std::size_t offset = 0;
};

}  // namespace glimmy