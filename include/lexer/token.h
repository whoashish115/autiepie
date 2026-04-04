#pragma once

#include "token_type.h"
#include <string>

struct Token {
    TokenType type;
    std::string value;

    Token(TokenType t, std::string v): type(t), value(std::move(v)) {}

    std::string to_string() const {
        return "Token(" + value + ")";
    }
};
