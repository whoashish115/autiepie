#include "automaton.h"
#include "parser/node/literal_node.h"
#include "parser/node/kleene_node.h"
#include "parser/node/plus_node.h"
#include "parser/node/question_node.h"
#include "parser/node/wildcard_node.h"
#include "parser/node/charclass_node.h"
#include "parser/node/anchor_node.h"
#include "parser/node/capture_group_node.h"
#include "parser/node/concat_node.h"
#include "parser/node/pipe_node.h"
#include "parser/node/epsilon_node.h"
#include <stdexcept>

#define WILDCARD_SYMBOL -1

NFA::NFA() : start_(nullptr) {}
NFA::~NFA() {
    for (NFAState* st : states_) delete st;
}

NFAState* NFA::make_state(int symbol) {
    NFAState* s = new NFAState(symbol);
    states_.push_back(s);
    return s;
}

void NFA::patch(const std::vector<NFAState**>& out_list, NFAState* target) {
    for (auto out : out_list) *out = target;
}

static void expand(std::set<NFAState*>& states, bool at_start, bool at_end) {
    std::vector<NFAState*> statelist(states.begin(), states.end());
    while (!statelist.empty()) {
        NFAState* s = statelist.back();
        statelist.pop_back();
        if (s->symbol == 0 && !s->is_char_class &&
            !s->is_start_anchor && !s->is_end_anchor) {
            if (s->next1 && states.find(s->next1) == states.end()) {
                states.insert(s->next1);
                statelist.push_back(s->next1);
            }
            if (s->next2 && states.find(s->next2) == states.end()) {
                states.insert(s->next2);
                statelist.push_back(s->next2);
            }
        }
        if (at_start && s->is_start_anchor && s->next1 && states.find(s->next1) == states.end()) {
            states.insert(s->next1);
            statelist.push_back(s->next1);
        }
        if (at_end && s->is_end_anchor && s->next1 && states.find(s->next1) == states.end()) {
            states.insert(s->next1);
            statelist.push_back(s->next1);
        }
    }
}

NFAFragment NFA::build_from_ast(const std::shared_ptr<ASTNode>& node) {
    if (!node) throw std::runtime_error("NFA: nullptr node");
    switch (node->node_type()) {
        case NodeType::EPSILON: {
            NFAState* s = make_state(0);
            return {s, {&s->next1}};
        }
        case NodeType::LITERAL: {
            auto lit = std::static_pointer_cast<LiteralNode>(node);
            NFAState* s = make_state(lit->literal[0]);
            return {s, {&s->next1}};
        }
        case NodeType::CONCAT: {
            auto concat = std::static_pointer_cast<ConcatNode>(node);
            auto left = build_from_ast(concat->left);
            auto right = build_from_ast(concat->right);
            patch(left.out, right.start);
            return {left.start, right.out};
        }
        case NodeType::PIPE: {
            auto pipe = std::static_pointer_cast<PipeNode>(node);
            auto left = build_from_ast(pipe->left);
            auto right = build_from_ast(pipe->right);
            NFAState* split = make_state(0);
            split->next1 = left.start;
            split->next2 = right.start;
            NFAState* merge = make_state(0);
            patch(left.out, merge);
            patch(right.out, merge);
            return {split, {&merge->next1}};
        }
        case NodeType::KLEENE: {
            auto kleene = std::static_pointer_cast<KleeneNode>(node);
            auto inner = build_from_ast(kleene->child);
            NFAState* split = make_state(0);
            split->next1 = inner.start;
            NFAState* merge = make_state(0);
            patch(inner.out, split);
            return {split, {&split->next2, &merge->next1}};
        }
        case NodeType::PLUS: {
            auto plus = std::static_pointer_cast<PlusNode>(node);
            auto inner = build_from_ast(plus->child);
            NFAState* loop = make_state(0);
            loop->next1 = inner.start;
            NFAState* merge = make_state(0);
            patch(inner.out, loop);
            return {inner.start, {&loop->next2, &merge->next1}};
        }
        case NodeType::QUESTION: {
            auto q = std::static_pointer_cast<QuestionNode>(node);
            auto inner = build_from_ast(q->child);
            NFAState* split = make_state(0);
            split->next1 = inner.start;
            NFAState* merge = make_state(0);
            patch(inner.out, merge);
            return {split, {&split->next2, &merge->next1}};
        }
        case NodeType::WILDCARD: {
            NFAState* s = make_state(WILDCARD_SYMBOL);
            return {s, {&s->next1}};
        }
        case NodeType::CHARCLASS: {
            auto cc = std::static_pointer_cast<CharClassNode>(node);
            NFAState* s = make_state(0);
            s->is_char_class = true;
            s->char_set = cc->chars;
            s->is_negated_class = cc->negated;
            return {s, {&s->next1}};
        }
        case NodeType::ANCHOR: {
            auto anchor = std::static_pointer_cast<AnchorNode>(node);
            NFAState* s = make_state(0);
            if (anchor->anchor_type == AnchorType::START)
                s->is_start_anchor = true;
            else
                s->is_end_anchor = true;
            return {s, {&s->next1}};
        }
        case NodeType::CAPTURE_GROUP: {
            auto cap = std::static_pointer_cast<CaptureGroupNode>(node);
            auto inner = build_from_ast(cap->child);
            NFAState* start_marker = make_state(0);
            start_marker->capture_id = cap->group_id;
            start_marker->is_capture_start = true;
            start_marker->next1 = inner.start;
            NFAState* end_marker = make_state(0);
            end_marker->capture_id = cap->group_id;
            end_marker->is_capture_end = true;
            patch(inner.out, end_marker);
            return {start_marker, {&end_marker->next1}};
        }
        default:
            throw std::runtime_error("NFA: unknown node type");
    }
}

void NFA::compile(const std::shared_ptr<ASTNode>& ast) {
    if (!ast) throw std::runtime_error("NFA: null AST");
    auto frag = build_from_ast(ast);
    start_ = frag.start;
    NFAState* accept = make_state(0);
    patch(frag.out, accept);
}

bool NFA::match(const std::string& text) {
    if (!start_) return false;
    std::set<NFAState*> current;
    current.insert(start_);
    expand(current, true, false);
    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        std::set<NFAState*> next;
        for (NFAState* state : current) {
            if (state->is_end_anchor) continue;
            bool matched = false;
            if (state->symbol == WILDCARD_SYMBOL) matched = true;
            else if (state->is_char_class) {
                if (state->is_negated_class)
                    matched = (state->char_set.find(c) == state->char_set.end());
                else
                    matched = (state->char_set.find(c) != state->char_set.end());
            }
            else if (state->symbol == c) matched = true;
            if (matched && state->next1) next.insert(state->next1);
        }
        expand(next, false, false);
        current = std::move(next);
        if (current.empty()) return false;
    }
    expand(current, false, true);
    for (NFAState* state : current)
        if (!state->next1 && !state->next2) return true;
    return false;
}

bool NFA::search(const std::string& text) {
    if (!start_) return false;
    std::set<NFAState*> current;
    current.insert(start_);
    expand(current, true, false);
    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        std::set<NFAState*> next;
        for (NFAState* state : current) {
            if (state->is_end_anchor) continue;
            bool matched = false;
            if (state->symbol == WILDCARD_SYMBOL) matched = true;
            else if (state->is_char_class) {
                if (state->is_negated_class)
                    matched = (state->char_set.find(c) == state->char_set.end());
                else
                    matched = (state->char_set.find(c) != state->char_set.end());
            } else if (state->symbol == c) matched = true;
            if (matched && state->next1) next.insert(state->next1);
        }
        expand(next, false, false);
        current = std::move(next);
        for (NFAState* s : current)
            if (!s->next1 && !s->next2) return true;
    }
    expand(current, false, true);
    for (NFAState* s : current)
        if (!s->next1 && !s->next2) return true;
    return false;
}
