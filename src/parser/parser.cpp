#include "../../include/parser/parser.h"
#include "../../include/parser/node/literal_node.h"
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
    return term();
}

std::shared_ptr<ASTNode> Parser::term() {
    return factor();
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
