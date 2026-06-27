#include "../../include/lexer/lexer.h"
#include <stdexcept>

std::vector<Token> Lexer::tokenize(const std::string& regex) {
    std::vector<Token> tokens;
    const std::string escapable = "*|`()+?.[]^$-,";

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

            if (i >= regex.size())
                throw std::runtime_error("Unexpected escape '`'");

            if (escapable.find(regex[i]) == std::string::npos)
                throw std::runtime_error(
                    std::string("Cannot escape: `") + regex[i]
                );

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
