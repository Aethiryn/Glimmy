#include "Symbols.h"

#include "common/SpellingIndex.h"

namespace glimmy {

namespace {

constexpr SymbolInfo SYMBOL_TABLE[] = {
#define GLM_SYMBOL(name, spelling, category) \
    {spelling, Symbol::name, SymbolCategory::category},
#include "lexer/token/macros/Symbols.glmdef"
#undef GLM_SYMBOL
};

const SpellingIndex<SymbolInfo>& index() {
    static const SpellingIndex<SymbolInfo> built(SYMBOL_TABLE);
    return built;
}

}  // namespace

const SymbolInfo* matchSymbol(std::string_view rest) noexcept {
    return index().findLongestPrefix(rest);
}

std::string_view symbolSpelling(Symbol symbol) noexcept {
    return SYMBOL_TABLE[static_cast<std::size_t>(symbol)].spelling;
}

}  // namespace glimmy