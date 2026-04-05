#pragma once

#include "token.h"
#include <vector>
#include <string>

class Lexer {
public:
    static std::vector<Token> tokenize(const std::string& regex);
};
