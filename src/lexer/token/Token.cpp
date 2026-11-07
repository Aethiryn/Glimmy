#include "Token.h"
#include <unordered_set>


const char* tokenTypeName(TokenType tokenType) {
    switch (tokenType) {
        case TokenType::End: return "End";
        case TokenType::Identifier: return "Identifier";
        case TokenType::Keyword: return "Keyword";
        case TokenType::Number: return "Number";
        case TokenType::Symbol: return "Symbol";
        case TokenType::Text: return "Text";
    }

    return "Unknown";
}

// cette liste va grandir au fur et a mesure
bool isKeyword(const std::string& word) {
    static const std::unordered_set<std::string> KEYWORDS = {
        "int",
        "String",
        "boolean",
        "void",
        "List",
        "if",
        "else",
        "for",
        "while",
        "return",
        "class",
        "route",
        "component",
        "import",
        "true",
        "false",
        "null",
        "this"
    };

    return KEYWORDS.count(word) > 0;
}


std::string describe(const Token& token) {
    return std::to_string(token.row) + ":" + std::to_string(token.column) + "  " +
           tokenTypeName(token.type) + "  '" + token.value + "'";
}