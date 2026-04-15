#pragma once

#include "ast_node.h"
#include <memory>

struct KleeneNode : public ASTNode {
    std::shared_ptr<ASTNode> child;

    explicit KleeneNode(std::shared_ptr<ASTNode> node)
        : child(std::move(node)) {}

    NodeType node_type() const override {
        return NodeType::KLEENE;
    }
};
