#pragma once
#include <string_view>


// simulateur de suicide
enum class Keyword {
	Abstract,
	Assert,
	Boolean,
	Break,
	Byte,
	Case,
	Catch,
	Char,
	Class,
	Const,
	Continue,
	Default,
	Do,
	Double,
	Else,
	Enum,
	Extends,
	Final,
	Finally,
	Float,
	For,
	Goto,
	If,
	Implements,
	Import,
	Instanceof,
	Int,
	Interface,
	Long,
	Native,
	New,
	Package,
	Private,
	Protected,
	Public,
	Return,
	Short,
	Static,
	Strictfp,
	Super,
	Switch,
	Synchronized,
	This,
	Throw,
	Throws,
	Transient,
	Try,
	Void,
	Volatile,
	While,
	Underscore,
	Exports,
	Module,
	NonSealed,
	Open,
	Opens,
	Permits,
	Provides,
	Record,
	Requires,
	Sealed,
	To,
	Transitive,
	Uses,
	Var,
	With,
	Yield,
	When,
	Route,
	Middleware,
	Component,
	View,
	Layout,
	Async,
	Await,
	Server,
	Client
};

enum class KeywordKind {
	Reserved,
	Contextual,
	Extension
};

struct KeywordInfo {
	std::string_view spelling;
	Keyword keyword;
	KeywordKind kind;
};

const KeywordInfo* findKeyword(std::string_view spelling) noexcept;
bool isReservedKeyword(std::string_view spelling) noexcept;
bool isContextualKeyword(std::string_view spelling) noexcept;