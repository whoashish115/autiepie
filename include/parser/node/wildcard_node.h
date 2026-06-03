#pragma once

#include "ast_node.h"

struct WildcardNode : public ASTNode {
    NodeType node_type() const override {
        return NodeType::WILDCARD;
    }
};
