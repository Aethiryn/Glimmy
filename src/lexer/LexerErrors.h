#pragma once

#include <string_view>

#include "common/Position.h"
#include "diagnostics/errors/LexerError.h"

namespace glimmy {

LexerError unexpectedCharacter(std::string_view character, const Position& at);
LexerError unterminatedString(const Position& start);
LexerError unterminatedCharacter(const Position& start);
LexerError unterminatedComment(const Position& start);
LexerError unknownEscape(std::string_view escape, const Position& at);
LexerError malformedNumber(std::string_view text, const Position& start);

}  // namespace glimmy