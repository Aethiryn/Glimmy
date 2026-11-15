#pragma once

#include <optional>

namespace glimmy {

inline bool isDigit(char character) noexcept {
    return character >= '0' && character <= '9';
}

inline bool isIdentStart(char character) noexcept {
    return (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') || character == '_';
}

inline bool isIdentPart(char character) noexcept {
    return isIdentStart(character) || isDigit(character);
}

inline bool isWhitespace(char character) noexcept {
    return character == ' ' || character == '\t' || character == '\n' || character == '\r';
}

inline bool isDigit(std::optional<char> character) noexcept { return character && isDigit(*character); }
inline bool isIdentStart(std::optional<char> character) noexcept { return character && isIdentStart(*character); }
inline bool isIdentPart(std::optional<char> character) noexcept { return character && isIdentPart(*character); }
inline bool isWhitespace(std::optional<char> character) noexcept { return character && isWhitespace(*character); }

}  // namespace glimmy