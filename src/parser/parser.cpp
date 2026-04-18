#include "../../include/parser/parser.h"

std::vector<Token> Parser::tokens_;
int                Parser::pos_ = 0;
int                Parser::len_ = 0;

std::shared_ptr<ASTNode> Parser::parse(const std::vector<Token>& tokens) {
    tokens_ = tokens;
    pos_ = 0;
    len_ = static_cast<int>(tokens.size());
    return nullptr;
}

TokenType Parser::peek() {
    if (pos_ < len_) return tokens_[pos_].type;
    return TokenType::T_EPSILON;
}

void Parser::eat() {
    pos_++;
}
