#pragma once

#include "ast_node.h"

enum class AnchorType {
    START,
    END
};

struct AnchorNode : public ASTNode {
    AnchorType anchor_type;

    explicit AnchorNode(AnchorType type)
        : anchor_type(type) {}

    NodeType node_type() const override {
        return NodeType::ANCHOR;
    }
};
