#include "Token.h"


const char* typeName(TokenType tokenType) {
    switch (tokenType) {
        case TokenType::End: return "End";
        case TokenType::Identifier: return "Identifier";
        case TokenType::Keyword: return "Keyword";
        case TokenType::Number: return "Number";
        case TokenType::Symbol: return "Symbol";
        case TokenType::Text: return "Text";
    }
}