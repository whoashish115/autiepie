#pragma once

#include "../lexer/token.h"
#include "node/ast_node.h"
#include "node/charclass_node.h"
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
    static int                capture_group_id_;

    static std::shared_ptr<ASTNode>  exp();
    static std::shared_ptr<ASTNode>  sub_exp();
    static std::shared_ptr<ASTNode>  term();

    struct SubTermResult {
        bool kleene_prefix = false;
        bool plus_prefix = false;
        bool ques_prefix = false;
        std::shared_ptr<ASTNode> node;
    };
    static SubTermResult sub_term();

    static std::shared_ptr<ASTNode>  factor();
    static std::shared_ptr<CharClassNode> parse_char_class();

    static TokenType peek();
    static void      eat();
};
