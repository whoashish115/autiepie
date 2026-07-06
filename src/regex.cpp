#include "../include/regex.h"
#include "../include/lexer/lexer.h"
#include "../include/parser/parser.h"
#include "../include/automaton.h"
#include <stdexcept>

Regex::Regex(const std::string& pattern) : pattern_(pattern) {
    try {
        auto tokens = Lexer::tokenize(pattern);
        auto ast = Parser::parse(tokens);
        nfa_ = std::make_shared<NFA>();
        nfa_->compile(ast);
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Regex compilation error: ") + e.what());
    }
}

bool Regex::match(const std::string& text) {
    if (!nfa_) throw std::runtime_error("Regex not compiled");
    return nfa_->match(text);
}

bool Regex::search(const std::string& text) {
    if (!nfa_) throw std::runtime_error("Regex not compiled");
    for (size_t i = 0; i <= text.length(); ++i) {
        if (nfa_->search(text.substr(i))) return true;
    }
    return false;
}
