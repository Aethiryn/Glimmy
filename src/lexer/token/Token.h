#pragma once

#include <string>
#include <string_view>
#include <variant>

#include "common/Position.h"
#include "lexer/token/Keywords.h"
#include "lexer/token/Symbols.h"

namespace glimmy {

enum class TokenType {
    Identifier,
    Keyword,
    IntegerLiteral,
    FloatingLiteral,
    CharacterLiteral,
    StringLiteral,
    TextBlock,
    BooleanLiteral,
    NullLiteral,
    Operator,
    Separator,
    End
};

using TokenDetail = std::variant<std::monostate, Keyword, Symbol>;

struct Token {
    TokenType type;
    std::string_view lexeme;
    Position position;
    TokenDetail detail = std::monostate{};
};

const char* tokenTypeName(TokenType tokenType);
std::string describe(const Token& token);

}  // namespace glimmy