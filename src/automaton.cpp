#include "../include/automaton.h"
#include <stdexcept>

NFA::NFA() : start_(nullptr) {}
NFA::~NFA() {}

void NFA::patch(const std::vector<NFAState**>& out_list, NFAState* target) {
    for (auto out : out_list) *out = target;
}

NFAFragment NFA::build_from_ast(const std::shared_ptr<ASTNode>& node) {
    if (!node) throw std::runtime_error("NFA: nullptr node");
    throw std::runtime_error("NFA: unknown node type");
}

void NFA::compile(const std::shared_ptr<ASTNode>& ast) {
    if (!ast) throw std::runtime_error("NFA: null AST");
    auto frag = build_from_ast(ast);
    start_ = frag.start;
}

bool NFA::match(const std::string& text) {
    return false;
}
