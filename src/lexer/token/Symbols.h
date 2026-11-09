#pragma once

#include <string_view>

namespace glimmy {

enum class Symbol {
#define GLM_SYMBOL(name, spelling, category) name,
#include "lexer/token/macros/Symbols.glmdef"
#undef GLM_SYMBOL
};

enum class SymbolCategory { Separator, Operator };

struct SymbolInfo {
    std::string_view spelling;
    Symbol symbol;
    SymbolCategory category;
};

const SymbolInfo* matchSymbol(std::string_view rest) noexcept;
std::string_view symbolSpelling(Symbol symbol) noexcept;

}  // namespace glimmy