#include "KeyList.h"

namespace {


// j'imagine que tout le monde sait que j'ai ecris ca n'est ce pas? #mdr 
constexpr KeywordInfo keywordList[] = {
	{"abstract", Keyword::Abstract, KeywordKind::Reserved},
	{"assert", Keyword::Assert, KeywordKind::Reserved},
	{"boolean", Keyword::Boolean, KeywordKind::Reserved},
	{"break", Keyword::Break, KeywordKind::Reserved},
	{"byte", Keyword::Byte, KeywordKind::Reserved},
	{"case", Keyword::Case, KeywordKind::Reserved},
	{"catch", Keyword::Catch, KeywordKind::Reserved},
	{"char", Keyword::Char, KeywordKind::Reserved},
	{"class", Keyword::Class, KeywordKind::Reserved},
	{"const", Keyword::Const, KeywordKind::Reserved},
	{"continue", Keyword::Continue, KeywordKind::Reserved},
	{"default", Keyword::Default, KeywordKind::Reserved},
	{"do", Keyword::Do, KeywordKind::Reserved},
	{"double", Keyword::Double, KeywordKind::Reserved},
	{"else", Keyword::Else, KeywordKind::Reserved},
	{"enum", Keyword::Enum, KeywordKind::Reserved},
	{"extends", Keyword::Extends, KeywordKind::Reserved},
	{"final", Keyword::Final, KeywordKind::Reserved},
	{"finally", Keyword::Finally, KeywordKind::Reserved},
	{"float", Keyword::Float, KeywordKind::Reserved},
	{"for", Keyword::For, KeywordKind::Reserved},
	{"goto", Keyword::Goto, KeywordKind::Reserved},
	{"if", Keyword::If, KeywordKind::Reserved},
	{"implements", Keyword::Implements, KeywordKind::Reserved},
	{"import", Keyword::Import, KeywordKind::Reserved},
	{"instanceof", Keyword::Instanceof, KeywordKind::Reserved},
	{"int", Keyword::Int, KeywordKind::Reserved},
	{"interface", Keyword::Interface, KeywordKind::Reserved},
	{"long", Keyword::Long, KeywordKind::Reserved},
	{"native", Keyword::Native, KeywordKind::Reserved},
	{"new", Keyword::New, KeywordKind::Reserved},
	{"package", Keyword::Package, KeywordKind::Reserved},
	{"private", Keyword::Private, KeywordKind::Reserved},
	{"protected", Keyword::Protected, KeywordKind::Reserved},
	{"public", Keyword::Public, KeywordKind::Reserved},
	{"return", Keyword::Return, KeywordKind::Reserved},
	{"short", Keyword::Short, KeywordKind::Reserved},
	{"static", Keyword::Static, KeywordKind::Reserved},
	{"strictfp", Keyword::Strictfp, KeywordKind::Reserved},
	{"super", Keyword::Super, KeywordKind::Reserved},
	{"switch", Keyword::Switch, KeywordKind::Reserved},
	{"synchronized", Keyword::Synchronized, KeywordKind::Reserved},
	{"this", Keyword::This, KeywordKind::Reserved},
	{"throw", Keyword::Throw, KeywordKind::Reserved},
	{"throws", Keyword::Throws, KeywordKind::Reserved},
	{"transient", Keyword::Transient, KeywordKind::Reserved},
	{"try", Keyword::Try, KeywordKind::Reserved},
	{"void", Keyword::Void, KeywordKind::Reserved},
	{"volatile", Keyword::Volatile, KeywordKind::Reserved},
	{"while", Keyword::While, KeywordKind::Reserved},
	{"_", Keyword::Underscore, KeywordKind::Reserved},
	{"exports", Keyword::Exports, KeywordKind::Contextual},
	{"module", Keyword::Module, KeywordKind::Contextual},
	{"non-sealed", Keyword::NonSealed, KeywordKind::Contextual},
	{"open", Keyword::Open, KeywordKind::Contextual},
	{"opens", Keyword::Opens, KeywordKind::Contextual},
	{"permits", Keyword::Permits, KeywordKind::Contextual},
	{"provides", Keyword::Provides, KeywordKind::Contextual},
	{"record", Keyword::Record, KeywordKind::Contextual},
	{"requires", Keyword::Requires, KeywordKind::Contextual},
	{"sealed", Keyword::Sealed, KeywordKind::Contextual},
	{"to", Keyword::To, KeywordKind::Contextual},
	{"transitive", Keyword::Transitive, KeywordKind::Contextual},
	{"uses", Keyword::Uses, KeywordKind::Contextual},
	{"var", Keyword::Var, KeywordKind::Contextual},
	{"with", Keyword::With, KeywordKind::Contextual},
	{"yield", Keyword::Yield, KeywordKind::Contextual},
	{"when", Keyword::When, KeywordKind::Contextual},
	{"route", Keyword::Route, KeywordKind::Extension},
	{"middleware", Keyword::Middleware, KeywordKind::Extension},
	{"component", Keyword::Component, KeywordKind::Extension},
	{"view", Keyword::View, KeywordKind::Extension},
	{"layout", Keyword::Layout, KeywordKind::Extension},
	{"async", Keyword::Async, KeywordKind::Extension},
	{"await", Keyword::Await, KeywordKind::Extension},
	{"server", Keyword::Server, KeywordKind::Extension},
	{"client", Keyword::Client, KeywordKind::Extension}
};

}

const KeywordInfo* findKeyword(std::string_view spelling) noexcept {
	for (const KeywordInfo& info : keywordList) {
		if (info.spelling == spelling) return &info;
	}
	return nullptr;
}

bool isReservedKeyword(std::string_view spelling) noexcept {
	const KeywordInfo* info = findKeyword(spelling);
	return info && info->kind != KeywordKind::Contextual;
}

bool isContextualKeyword(std::string_view spelling) noexcept {
	const KeywordInfo* info = findKeyword(spelling);
	return info && info->kind == KeywordKind::Contextual;
}