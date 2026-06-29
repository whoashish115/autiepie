#pragma once

enum class NodeType {
    LITERAL,
    KLEENE,
    CONCAT,
    PIPE,
    PLUS,
    QUESTION,
    WILDCARD,
    CHARCLASS,
    ANCHOR,
    CAPTURE_GROUP,
    EPSILON
};

struct ASTNode {
    virtual ~ASTNode() = default;
    virtual NodeType node_type() const = 0;
};
