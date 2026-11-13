#include "lexer/LexerErrors.h"
#include "reporting/Log.h"

int main() {
  glimmy::error(glimmy::unexpectedCharacter("!", {1, 1}));

  return 1;
}