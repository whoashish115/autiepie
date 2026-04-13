#pragma once

#include "ast_node.h"
#include <string>

struct LiteralNode : public ASTNode {
    std::string literal;

    explicit LiteralNode(std::string lit)
        : literal(std::move(lit)) {}

    NodeType node_type() const override {
        return NodeType::LITERAL;
    }
};
