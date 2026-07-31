#pragma once
#include <memory>
#include <vector>
#include <set>
#include <string>
#include "parser/node/ast_node.h"

struct NFAState {
    int symbol;
    std::set<char> char_set;
    bool is_char_class = false;
    bool is_negated_class = false;
    bool is_start_anchor = false;
    bool is_end_anchor = false;
    int capture_id = -1;
    bool is_capture_start = false;
    bool is_capture_end = false;
    NFAState* next1 = nullptr;
    NFAState* next2 = nullptr;

    NFAState(int sym) : symbol(sym) {}
};

struct NFAFragment {
    NFAState* start;
    std::vector<NFAState**> out;
    NFAFragment(NFAState* s, std::vector<NFAState**> o) : start(s), out(o) {}
};

class NFA {
public:
    NFA();
    ~NFA();
    void compile(const std::shared_ptr<ASTNode>& ast);
    bool match(const std::string& text);
    bool search(const std::string& text);

private:
    NFAState* start_;
    std::vector<NFAState*> states_;

    NFAState* make_state(int symbol);
    void patch(const std::vector<NFAState**>& out_list, NFAState* target);
    NFAFragment build_from_ast(const std::shared_ptr<ASTNode>& node);
};
