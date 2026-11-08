#include "Keywords.h"

#include <cstddef>
#include <unordered_map>

namespace glimmy {

namespace {

constexpr KeywordInfo KEYWORD_TABLE[] = {
#define GLM_KEYWORD(name, spelling, kind) \
    {spelling, Keyword::name, KeywordKind::kind},
#include "lexer/token/Keywords.def"
#undef GLM_KEYWORD
};

// L'ordre de la table suit celui de l'enum : l'index d'un mot-clé est sa valeur.
constexpr std::size_t KEYWORD_COUNT = sizeof(KEYWORD_TABLE) / sizeof(KEYWORD_TABLE[0]);

using KeywordIndex = std::unordered_map<std::string_view, const KeywordInfo*>;

const KeywordIndex& index() {
    static const KeywordIndex built = [] {
        KeywordIndex map;
        map.reserve(KEYWORD_COUNT);
        for (const KeywordInfo& info : KEYWORD_TABLE) map.emplace(info.spelling, &info);
        return map;
    }();
    return built;
}

}  // namespace

const KeywordInfo* findKeyword(std::string_view spelling) noexcept {
    const auto& map = index();
    const auto it = map.find(spelling);
    return it == map.end() ? nullptr : it->second;
}

std::string_view keywordSpelling(Keyword keyword) noexcept {
    return KEYWORD_TABLE[static_cast<std::size_t>(keyword)].spelling;
}

bool isReservedKeyword(std::string_view spelling) noexcept {
    const KeywordInfo* info = findKeyword(spelling);
    return info && info->kind == KeywordKind::Reserved;
}

bool isContextualKeyword(std::string_view spelling) noexcept {
    const KeywordInfo* info = findKeyword(spelling);
    return info && info->kind != KeywordKind::Reserved;
}

}  // namespace glimmy
