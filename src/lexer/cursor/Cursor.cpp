#include "Cursor.h"

namespace glimmy {

Cursor::Cursor(std::string_view source) noexcept : _source(source) { }

bool Cursor::isAtEnd() const noexcept {
    return this->_position.offset >= this->_source.size();
}

std::optional<char> Cursor::peek(std::size_t ahead) const noexcept {
    const std::size_t index = this->_position.offset + ahead;
    if (index >= this->_source.size()) return std::nullopt;

    return this->_source[index];
}

std::optional<char> Cursor::advance() noexcept {
    if (isAtEnd()) return std::nullopt;

    const char c = this->_source[this->_position.offset++];
    if (c == '\n') {
        this->_position.row++;
        this->_position.column = 1;
    } else {
        this->_position.column++;
    }
    return c;
}

bool Cursor::match(char expected) noexcept {
    if (peek() != expected) return false;
    advance();
    return true;
}

Position Cursor::position() const noexcept { return this->_position; }
int Cursor::row() const noexcept { return this->_position.row; }
int Cursor::column() const noexcept { return this->_position.column; }

std::string_view Cursor::sliceFrom(const Position& from) const noexcept {
    return this->_source.substr(from.offset, this->_position.offset - from.offset);
}

std::string_view Cursor::remaining() const noexcept {
    return _source.substr(_position.offset);
}

}  // namespace glimmy