#pragma once
#include <cstddef>
#include <string>


namespace glimmy {

std::size_t displayWidth(const std::string& string, std::size_t bytes);
std::size_t utf8Len(unsigned char leadByte);

}  // namespace glimmy
