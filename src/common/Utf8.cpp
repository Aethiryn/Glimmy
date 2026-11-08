#include "Utf8.h"

#include <algorithm>

namespace glimmy {

std::size_t displayWidth(const std::string& string, size_t bytes) {
    size_t width = 0;

    for (size_t i = 0; i < std::min(bytes, string.size()); i++)
        if ((static_cast<unsigned char>(string[i]) & 0xC0) != 0x80) width++;
    
    return width;
}

std::size_t utf8Len(unsigned char character) {
    return character >= 0xF0  ?
        4 : character >= 0xE0 ?
        3 : character >= 0xC0 ?
        2 : 1;
}

}  // namespace glimmy
