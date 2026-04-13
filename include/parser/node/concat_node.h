#pragma once

#include "ast_node.h"
#include <memory>

struct ConcatNode : public ASTNode {
    std::shared_ptr<ASTNode> left;
    std::shared_ptr<ASTNode> right;

    ConcatNode(std::shared_ptr<ASTNode> l, std::shared_ptr<ASTNode> r)
        : left(std::move(l)), right(std::move(r)) {}

    NodeType node_type() const override {
        return NodeType::CONCAT;
    }
};
