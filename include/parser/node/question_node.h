#pragma once

#include "ast_node.h"
#include <memory>

struct QuestionNode : public ASTNode {
    std::shared_ptr<ASTNode> child;

    explicit QuestionNode(std::shared_ptr<ASTNode> node)
        : child(std::move(node)) {}

    NodeType node_type() const override {
        return NodeType::QUESTION;
    }
};
