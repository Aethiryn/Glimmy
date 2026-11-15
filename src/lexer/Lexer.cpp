#include "Lexer.h"

#include <cstddef>
#include <string_view>

#include "common/Utf8.h"
#include "lexer/CharClass.h"
#include "lexer/LexerErrors.h"
#include "lexer/token/Keywords.h"
#include "lexer/token/Symbols.h"

namespace glimmy {

namespace {

void advanceCharacter(Cursor& cursor) {
    const auto lead = cursor.peek();
    if (!lead) return;

    const std::size_t length = utf8Len(static_cast<unsigned char>(*lead));
    for (std::size_t i = 0; i < length && !cursor.isAtEnd(); i++) cursor.advance();
}

}  // namespace



Lexer::Lexer(std::string_view source) noexcept : _cursor(source) { }



std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (true) {
        skipTrivia();

        const auto current = _cursor.peek();
        if (!current) break;

        if (isDigit(*current)) tokens.push_back(readNumber());
        else if (isIdentStart(*current)) tokens.push_back(readWord());
        else if (*current == '"') tokens.push_back(readString());
        else if (*current == '\'') tokens.push_back(readCharacter());
        else tokens.push_back(readSymbol());
    }

    tokens.push_back(makeToken(TokenType::End, _cursor.position()));
    return tokens;
}



void Lexer::skipTrivia() {
    while (!_cursor.isAtEnd()) {
        if (isWhitespace(_cursor.peek())) {
            _cursor.advance();
        } else if (_cursor.peek() == '/' && _cursor.peek(1) == '/') {
            while (!_cursor.isAtEnd() && _cursor.peek() != '\n') _cursor.advance();
        } else if (_cursor.peek() == '/' && _cursor.peek(1) == '*') {
            const Position start = _cursor.position();
            _cursor.advance();
            _cursor.advance();

            while (!(_cursor.peek() == '*' && _cursor.peek(1) == '/')) {
                if (_cursor.isAtEnd()) throw unterminatedComment(start);
                _cursor.advance();
            }

            _cursor.advance();
            _cursor.advance();
        } else {
            break;
        }
    }
}

void Lexer::consumeEscape() {
    const Position backslash = _cursor.position();
    _cursor.advance();

    const auto escaped = _cursor.peek();
    if (!escaped || *escaped == '\n') return;

    switch (*escaped) {
        case 'n':
        case 't':
        case 'r':
        case '"':
        case '\'':
        case '\\':
            _cursor.advance();
            return;
        default:
            break;
    }

    const Position escapeStart = _cursor.position();
    advanceCharacter(_cursor);
    
    throw unknownEscape(_cursor.sliceFrom(escapeStart), backslash);
}



// j'aime pas cette fonction
Token Lexer::readWord() {
    const Position start = _cursor.position();
    while (isIdentPart(_cursor.peek())) _cursor.advance();

    const std::string_view word = _cursor.sliceFrom(start);

    if (word == "true" || word == "false") return makeToken(TokenType::BooleanLiteral, start);
    if (word == "null") return makeToken(TokenType::NullLiteral, start);

    const KeywordInfo* info = findKeyword(word);
    if (!info) return makeToken(TokenType::Identifier, start);

    const TokenType type =
        info->kind == KeywordKind::Reserved ? TokenType::Keyword : TokenType::Identifier;
    
    return this->makeToken(type, start, info->keyword);
}



Token Lexer::readNumber() {
    const Position start = _cursor.position();
    bool isFloating = false;

    while (isDigit(_cursor.peek())) _cursor.advance();

    if (_cursor.peek() == '.' && isDigit(_cursor.peek(1))) {
        isFloating = true;
        _cursor.advance();
        while (isDigit(_cursor.peek())) _cursor.advance();
    }

    if (isIdentStart(_cursor.peek())) {
        while (isIdentPart(_cursor.peek())) _cursor.advance();
        throw malformedNumber(_cursor.sliceFrom(start), start);
    }

    return this->makeToken(isFloating ? TokenType::FloatingLiteral : TokenType::IntegerLiteral, start);
}



Token Lexer::readString() {
    const Position start = _cursor.position();
    _cursor.advance();

    while (true) {
        const auto current = _cursor.peek();
        if (!current || *current == '\n') throw unterminatedString(start);
        if (*current == '"') break;

        if (*current == '\\') consumeEscape();
        else _cursor.advance();
    }

    _cursor.advance();
    return this->makeToken(TokenType::StringLiteral, start);
}



Token Lexer::readCharacter() {
    const Position start = _cursor.position();
    _cursor.advance();

    const auto current = _cursor.peek();
    if (!current || *current == '\n' || *current == '\'') throw unterminatedCharacter(start);

    if (*current == '\\') consumeEscape();
    else advanceCharacter(_cursor);

    if (_cursor.peek() != '\'') throw unterminatedCharacter(start);

    _cursor.advance();
    return this->makeToken(TokenType::CharacterLiteral, start);
}



Token Lexer::readSymbol() {
    const Position start = _cursor.position();
    const SymbolInfo* info = matchSymbol(_cursor.remaining());

    if (!info) {
        advanceCharacter(_cursor);
        throw unexpectedCharacter(_cursor.sliceFrom(start), start);
    }

    for (std::size_t i = 0; i < info->spelling.size(); i++) _cursor.advance();

    const TokenType type =
        info->category == SymbolCategory::Separator ? TokenType::Separator : TokenType::Operator;
    return this->makeToken(type, start, info->symbol);
}



Token Lexer::makeToken(TokenType type, const Position& start, TokenDetail detail) const {
    return Token{type, _cursor.sliceFrom(start), start, detail};
}


}  // namespace glimmy