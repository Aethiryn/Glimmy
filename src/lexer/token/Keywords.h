#pragma once
#include <string_view>

namespace glimmy {

enum class Keyword {
#define GLM_KEYWORD(name, spelling, kind) name,
#include "lexer/token/Keywords.def"
#undef GLM_KEYWORD
};

enum class KeywordKind {
    Reserved,    // jamais utilisable comme identifiant
    Contextual,  // mot-clé seulement dans certains contextes (var, record, when...)
    Extension    // ajouté par le langage web (route, view, component...), contextuel aussi
};

struct KeywordInfo {
    std::string_view spelling;
    Keyword keyword;
    KeywordKind kind;
};

const KeywordInfo* findKeyword(std::string_view spelling) noexcept;
std::string_view keywordSpelling(Keyword keyword) noexcept;

// Vrai uniquement pour KeywordKind::Reserved.
bool isReservedKeyword(std::string_view spelling) noexcept;
// Vrai pour Contextual et Extension : ces mots restent des identifiants valides.
bool isContextualKeyword(std::string_view spelling) noexcept;

}  // namespace glimmy
