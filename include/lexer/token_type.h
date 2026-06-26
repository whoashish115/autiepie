#pragma once

enum class TokenType {
    T_KLEENE_CLOSURE,
    T_PIPE,
    T_LITERAL,
    T_EPSILON,
    T_LEFT_PARENTHESES,
    T_RIGHT_PARENTHESES,
    T_ESCAPE,
    T_PLUS,
    T_QUESTION,
    T_DOT,
    T_LEFT_BRACKET,
    T_RIGHT_BRACKET,
    T_DASH,
    T_CARET,
    T_DOLLAR,
    T_CARET_BRACKET
};
