#pragma once
#include <cstddef>
#include <string>

// Nombre de caractères affichés dans les `bytes` premiers octets d'une chaîne UTF-8.
namespace glimmy {

std::size_t displayWidth(const std::string& string, std::size_t bytes);

// Taille en octets du caractère UTF-8 qui commence par `leadByte`.
std::size_t utf8Len(unsigned char leadByte);

}  // namespace glimmy
