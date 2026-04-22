#include "../../include/parser/parser.h"
#include "../../include/parser/node/literal_node.h"
#include "../../include/parser/node/concat_node.h"
#include "../../include/parser/node/pipe_node.h"
#include <stdexcept>

std::vector<Token> Parser::tokens_;
int                Parser::pos_ = 0;
int                Parser::len_ = 0;

std::shared_ptr<ASTNode> Parser::parse(const std::vector<Token>& tokens) {
    tokens_ = tokens;
    pos_ = 0;
    len_ = static_cast<int>(tokens.size());
    return exp();
}

std::shared_ptr<ASTNode> Parser::exp() {
    auto t = term();

    auto sub = sub_exp();
    if (sub) {
        return std::make_shared<PipeNode>(t, sub);
    }

    return t;
}

std::shared_ptr<ASTNode> Parser::sub_exp() {
    if (peek() == TokenType::T_PIPE) {
        eat();
        return term();
    }

    return nullptr;
}

std::shared_ptr<ASTNode> Parser::term() {
    auto f  = factor();
    auto st = sub_term();

    if (!st) return f;
    return std::make_shared<ConcatNode>(f, st);
}

std::shared_ptr<ASTNode> Parser::sub_term() {
    if (pos_ >= len_) return nullptr;

    if (peek() == TokenType::T_LITERAL) {
        auto f  = factor();
        auto st = sub_term();

        if (!st) return f;
        return std::make_shared<ConcatNode>(f, st);
    }

    return nullptr;
}

std::shared_ptr<ASTNode> Parser::factor() {
    if (pos_ >= len_) {
        throw std::runtime_error("Parser: unexpected end of expression");
    }

    if (peek() == TokenType::T_LITERAL) {
        std::string val = tokens_[pos_].value;
        eat();
        return std::make_shared<LiteralNode>(val);
    }

    throw std::runtime_error("Parser: unexpected token " + tokens_[pos_].value);
}

TokenType Parser::peek() {
    if (pos_ < len_) return tokens_[pos_].type;
    return TokenType::T_EPSILON;
}

void Parser::eat() {
    pos_++;
}
