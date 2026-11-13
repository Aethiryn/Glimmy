#pragma once

#include <optional>

namespace glimmy {

inline bool isDigit(char c) noexcept {
    return c >= '0' && c <= '9';
}

inline bool isIdentStart(char c) noexcept {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

inline bool isIdentPart(char c) noexcept {
    return isIdentStart(c) || isDigit(c);
}

inline bool isWhitespace(char c) noexcept {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

inline bool isDigit(std::optional<char> c) noexcept { return c && isDigit(*c); }
inline bool isIdentStart(std::optional<char> c) noexcept { return c && isIdentStart(*c); }
inline bool isIdentPart(std::optional<char> c) noexcept { return c && isIdentPart(*c); }
inline bool isWhitespace(std::optional<char> c) noexcept { return c && isWhitespace(*c); }

}  // namespace glimmy