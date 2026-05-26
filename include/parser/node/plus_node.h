#pragma once

#include "ast_node.h"
#include <memory>

struct PlusNode : public ASTNode {
    std::shared_ptr<ASTNode> child;

    explicit PlusNode(std::shared_ptr<ASTNode> node)
        : child(std::move(node)) {}

    NodeType node_type() const override {
        return NodeType::PLUS;
    }
};
