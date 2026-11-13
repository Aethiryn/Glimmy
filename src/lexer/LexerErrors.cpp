#include "LexerErrors.h"

#include <string>

namespace glimmy {

LexerError unexpectedCharacter(std::string_view character, const Position& at) {
    return LexerError({
        .title   = "Unexpected character",
        .message = "'" + std::string(character) + "' is not valid here",
        .hint    = "Remove it or check for a typo",
        .row     = at.row,
        .column  = at.column,
        .length  = 1
    });
}

LexerError unterminatedString(const Position& start) {
    return LexerError({
        .title   = "Unterminated string",
        .message = "missing closing quote",
        .hint    = "Add a closing \" at the end of the string",
        .row     = start.row,
        .column  = start.column,
        .length  = 0
    });
}

LexerError unterminatedCharacter(const Position& start) {
    return LexerError({
        .title   = "Invalid character literal",
        .message = "a character literal holds exactly one character",
        .hint    = "Use double quotes for text, or close the literal with '",
        .row     = start.row,
        .column  = start.column,
        .length  = 0
    });
}

LexerError unterminatedComment(const Position& start) {
    return LexerError({
        .title   = "Unterminated comment",
        .message = "this comment is never closed",
        .hint    = "Add */ to close the comment",
        .row     = start.row,
        .column  = start.column,
        .length  = 2
    });
}

LexerError unknownEscape(std::string_view escape, const Position& at) {
    return LexerError({
        .title   = "Unknown escape sequence",
        .message = "'\\" + std::string(escape) + "' is not a valid escape",
        .hint    = "Valid escapes are \\n, \\t, \\r, \\\", \\' and \\\\",
        .row     = at.row,
        .column  = at.column,
        .length  = 2
    });
}

LexerError malformedNumber(std::string_view text, const Position& start) {
    return LexerError({
        .title   = "Malformed number",
        .message = "'" + std::string(text) + "' is not a valid number",
        .hint    = "Check the digits and the decimal point",
        .row     = start.row,
        .column  = start.column,
        .length  = static_cast<int>(text.size())
    });
}

}  // namespace glimmy