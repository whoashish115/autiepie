#include "../../include/lexer/lexer.h"

std::vector<Token> Lexer::tokenize(const std::string& regex) {
    std::vector<Token> tokens;

    size_t i = 0;

    while (i + 1 < regex.size()) {
        char c = regex[i];

        if (c == '*')
            tokens.push_back(Token(TokenType::T_KLEENE_CLOSURE, "*"));

        else if (c == '|')
            tokens.push_back(Token(TokenType::T_PIPE, "|"));

        else
            tokens.push_back(Token(TokenType::T_LITERAL, std::string(1, c)));

        i++;
    }

    return tokens;
}
