#pragma once

#include "ast_node.h"
#include <string>
#include <set>

struct CharClassNode : public ASTNode {
    std::set<char> chars;
    bool negated;

    explicit CharClassNode(bool neg = false)
        : negated(neg) {}

    NodeType node_type() const override {
        return NodeType::CHARCLASS;
    }
};
