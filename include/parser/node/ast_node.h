#pragma once

enum class NodeType {
    LITERAL,
    KLEENE,
    CONCAT,
    PIPE,
    PLUS,
    EPSILON
};

struct ASTNode {
    virtual ~ASTNode() = default;
    virtual NodeType node_type() const = 0;
};
