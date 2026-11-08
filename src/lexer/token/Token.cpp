#include "Token.h"


namespace glimmy {

const char* tokenTypeName(TokenType tokenType) {
    switch (tokenType) {
        case TokenType::End: return "End";
        case TokenType::Identifier: return "Identifier";
        case TokenType::Keyword: return "Keyword";
        case TokenType::IntegerLiteral: return "IntegerLiteral";
        case TokenType::FloatingLiteral: return "FloatingLiteral";
        case TokenType::CharacterLiteral: return "CharacterLiteral";
        case TokenType::StringLiteral: return "StringLiteral";
        case TokenType::TextBlock: return "TextBlock";
        case TokenType::BooleanLiteral: return "BooleanLiteral";
        case TokenType::NullLiteral: return "NullLiteral";
        case TokenType::Operator: return "Operator";
        case TokenType::Separator: return "Separator";
    }

    return "Unknown";
}

std::string describe(const Token& token) {
    return std::to_string(token.row) + ":" + std::to_string(token.column) + "  " +
           tokenTypeName(token.type) + "  '" + token.value + "'";
}

}  // namespace glimmy
