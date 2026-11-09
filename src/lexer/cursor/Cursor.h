#pragma once

#include <cstddef>
#include <optional>
#include <string_view>

namespace glimmy {

struct Position {
    int row = 1;
    int column = 1;
    std::size_t offset = 0;
};


class Cursor {
    private:
        std::string_view _source;
        Position _position;
    
    public:
        explicit Cursor(std::string_view source) noexcept : _source(source) { }

        [[nodiscard]] bool isAtEnd() const noexcept { return _position.offset >= _source.size(); }
        
        [[nodiscard]] std::optional<char> peek(std::size_t ahead = 0) const noexcept {
            const std::size_t index = _position.offset + ahead;
            if (index >= _source.size()) return std::nullopt;
            
            return _source[index];
        }

        std::optional<char> advance() noexcept {
            if (this->isAtEnd()) return std::nullopt;
            const char c = _source[_position.offset++];

            if (c == '\n') {
                _position.row++;
                _position.column = 1;
            } else {
                _position.column++;
            }

            return c;
        }
        
        bool match(char expected) noexcept {
            if (this->peek() != expected) return false;

            this->advance();
            return true;
        }

        [[nodiscard]] Position position() const noexcept { return _position; }
        [[nodiscard]] int row() const noexcept { return _position.row; }
        [[nodiscard]] int column() const noexcept { return _position.column; }
        
        [[nodiscard]] std::string_view sliceFrom(const Position& from) const noexcept {
            return _source.substr(from.offset, _position.offset - from.offset);
        }
};

}  // namespace glimmy