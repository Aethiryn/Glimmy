#pragma once
#include <string>


enum class TokenType {
    Number, Text, Identifier, Keyword, Symbol, End
};


struct Token {
    TokenType type;

    std::string value;

    int row;
    int column;
};


const char* typeName(TokenType tokenType);