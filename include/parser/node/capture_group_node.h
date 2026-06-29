#pragma once

#include "ast_node.h"
#include <memory>

struct CaptureGroupNode : public ASTNode {
    std::shared_ptr<ASTNode> child;
    int group_id;

    explicit CaptureGroupNode(std::shared_ptr<ASTNode> node, int id = 0)
        : child(std::move(node)), group_id(id) {}

    NodeType node_type() const override {
        return NodeType::CAPTURE_GROUP;
    }
};
