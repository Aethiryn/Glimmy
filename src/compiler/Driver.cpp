#include "Driver.h"

#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "diagnostics/GlimmyError.h"
#include "lexer/Lexer.h"
#include "reporting/Log.h"
#include "source/SourceFile.h"

namespace glimmy {

namespace {

constexpr int ExitSuccess = 0;
constexpr int ExitCompileError = 1;
constexpr int ExitUsageError = 2;

void printUsage() {
    std::cerr << "Usage: glimmy <file.glm> [--tokens]\n";
}

}  // namespace



int Driver::run(int argc, char** argv) {
    std::string path;
    bool showTokens = false;

    for (int i = 1; i < argc; i++) {
        const std::string_view argument = argv[i];

        if (argument == "--tokens") {
            showTokens = true;
        } else if (path.empty() && !argument.starts_with("--")) {
            path = std::string(argument);
        } else {
            printUsage();
            return ExitUsageError;
        }
    }

    if (path.empty()) {
        printUsage();
        return ExitUsageError;
    }

    return this->compileFile(path, showTokens);
}



int Driver::compileFile(const std::string& path, bool showTokens) {
    const auto source = SourceFile::read(path);
    if (!source) {
        std::cerr << "Cannot open file: " << path << "\n";
        return ExitUsageError;
    }

    try {
        const std::vector<Token> tokens = Lexer(source->content).tokenize();

        if (showTokens) {
            for (const Token& token : tokens) std::cout << describe(token) << "\n";
        } else {
            std::cout << path << ": " << tokens.size() - 1 << " tokens\n";
        }

        return ExitSuccess;
    } catch (GlimmyError& e) {
        Diagnostic& diagnostic = e.diagnostic();
        diagnostic.file = source->path;
        diagnostic.sourceLine = source->line(diagnostic.row);

        error(e);
        return ExitCompileError;
    }
}

}  // namespace glimmy