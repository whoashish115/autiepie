#pragma once

#include "ast_node.h"

class EpsilonNode : public ASTNode {
public:
    EpsilonNode() = default;
    NodeType node_type() const override { return NodeType::EPSILON; }
};
