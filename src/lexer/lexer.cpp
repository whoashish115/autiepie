#include "../../include/lexer/lexer.h"

std::vector<Token> Lexer::tokenize(const std::string& regex) {
    std::vector<Token> tokens;

    size_t i = 0;

    while (i < regex.size()) {
        char c = regex[i];

        if (c == '*')
            tokens.push_back(Token(TokenType::T_KLEENE_CLOSURE, "*"));

        else if (c == '+')
            tokens.push_back(Token(TokenType::T_PLUS, "+"));

        else if (c == '?')
            tokens.push_back(Token(TokenType::T_QUESTION, "?"));

        else if (c == '.')
            tokens.push_back(Token(TokenType::T_DOT, "."));

        else if (c == '^')
            tokens.push_back(Token(TokenType::T_CARET, "^"));

        else if (c == '$')
            tokens.push_back(Token(TokenType::T_DOLLAR, "$"));

        else if (c == '|')
            tokens.push_back(Token(TokenType::T_PIPE, "|"));

        else if (c == '[') {
            if (i + 1 < regex.size() && regex[i + 1] == '^') {
                tokens.push_back(Token(TokenType::T_CARET_BRACKET, "[^"));
                i++;
            } else {
                tokens.push_back(Token(TokenType::T_LEFT_BRACKET, "["));
            }
        }

        else if (c == ']')
            tokens.push_back(Token(TokenType::T_RIGHT_BRACKET, "]"));

        else if (c == '-')
            tokens.push_back(Token(TokenType::T_DASH, "-"));

        else if (c == '(')
            tokens.push_back(Token(TokenType::T_LEFT_PARENTHESES, "("));

        else if (c == ')')
            tokens.push_back(Token(TokenType::T_RIGHT_PARENTHESES, ")"));

        else if (c == '`') {
            i++;

            tokens.push_back(
                Token(TokenType::T_LITERAL, std::string(1, regex[i]))
            );
        }

        else {
            tokens.push_back(
                Token(TokenType::T_LITERAL, std::string(1, c))
            );
        }

        i++;
    }

    return tokens;
}
