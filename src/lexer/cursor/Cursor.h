#pragma once

#include <cstddef>
#include <optional>
#include <string_view>

#include "common/Position.h"

namespace glimmy {

class Cursor {
    private:
        std::string_view _source;
        Position _position;

    public:
        explicit Cursor(std::string_view source) noexcept;

        [[nodiscard]] bool isAtEnd() const noexcept;

        [[nodiscard]] std::optional<char> peek(std::size_t ahead = 0) const noexcept;

        std::optional<char> advance() noexcept;

        bool match(char expected) noexcept;

        [[nodiscard]] Position position() const noexcept;
        [[nodiscard]] int row() const noexcept;
        [[nodiscard]] int column() const noexcept;

        [[nodiscard]] std::string_view sliceFrom(const Position& from) const noexcept;
        [[nodiscard]] std::string_view remaining() const noexcept;
};

}  // namespace glimmy