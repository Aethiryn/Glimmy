#include "Keywords.h"

#include "common/SpellingIndex.h"

namespace glimmy {

namespace {

constexpr KeywordInfo KEYWORD_TABLE[] = {
#define GLM_KEYWORD(name, spelling, kind) \
    {spelling, Keyword::name, KeywordKind::kind},
#include "lexer/token/macros/Keywords.glmdef"
#undef GLM_KEYWORD
};

const SpellingIndex<KeywordInfo>& index() {
    static const SpellingIndex<KeywordInfo> built(KEYWORD_TABLE);
    return built;
}

}  // namespace

const KeywordInfo* findKeyword(std::string_view spelling) noexcept {
    return index().find(spelling);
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