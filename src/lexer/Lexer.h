#pragma once

#include <string_view>
#include <vector>

#include "lexer/cursor/Cursor.h"
#include "lexer/token/Token.h"

namespace glimmy {

class Lexer {
    public:
        explicit Lexer(std::string_view source) noexcept;

        [[nodiscard]] std::vector<Token> tokenize();
    
    private:
        Cursor _cursor;

        void skipTrivia();
        void consumeEscape();

        Token readWord();
        Token readNumber();
        Token readString();
        Token readCharacter();
        Token readSymbol();

        Token makeToken(TokenType type, const Position& start, TokenDetail detail = std::monostate{}) const;
};

}  // namespace glimmy