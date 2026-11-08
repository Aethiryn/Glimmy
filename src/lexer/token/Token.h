#pragma once
#include <string>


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


struct Token {
    TokenType type;

    std::string value;

    int row;
    int column;
};


const char* tokenTypeName(TokenType tokenType);
std::string describe(const Token& token);

}  // namespace glimmy
