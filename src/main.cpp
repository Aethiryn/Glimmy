#include "diagnostics/errors/LexerError.h"
#include "reporting/Log.h"

int main() {
    glimmy::error(glimmy::LexerError({
        .title      = "Unterminated string",
        .message    = "missing closing quote",
        .hint       = "Add a closing \" at the end of the string",
        .file       = "example.glm",
        .sourceLine = "let text = \"hello neighbor;",
        .trace      = {},
        .row        = 5,
        .column     = 12,
        .length     = 0
    }));

    return 1;
}