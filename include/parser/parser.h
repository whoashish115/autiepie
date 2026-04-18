#pragma once

#include "../lexer/token.h"
#include "node/ast_node.h"
#include <memory>
#include <vector>
#include <string>

class Parser {
public:
    static std::shared_ptr<ASTNode> parse(const std::vector<Token>& tokens);

private:
    static std::vector<Token> tokens_;
    static int                pos_;
    static int                len_;

    static TokenType peek();
    static void      eat();
};
