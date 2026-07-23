#include "parser/parser.h"
#include "parser/node/literal_node.h"
#include "parser/node/kleene_node.h"
#include "parser/node/plus_node.h"
#include "parser/node/question_node.h"
#include "parser/node/concat_node.h"
#include "parser/node/pipe_node.h"
#include "parser/node/wildcard_node.h"
#include "parser/node/charclass_node.h"
#include "parser/node/anchor_node.h"
#include "parser/node/capture_group_node.h"
#include "parser/node/epsilon_node.h"
#include <stdexcept>

std::vector<Token> Parser::tokens_;
int                Parser::pos_ = 0;
int                Parser::len_ = 0;
int                Parser::capture_group_id_ = 0;

std::shared_ptr<ASTNode> Parser::parse(const std::vector<Token>& tokens) {
    if (tokens.empty()) {
        return std::make_shared<EpsilonNode>();
    }
    tokens_ = tokens;
    pos_ = 0;
    len_ = static_cast<int>(tokens.size());
    capture_group_id_ = 0;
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
    if (pos_ >= len_) return nullptr;

    if (peek() == TokenType::T_RIGHT_PARENTHESES) return nullptr;

    if (peek() == TokenType::T_PIPE) {
        eat();

        std::shared_ptr<ASTNode> t;
        if (pos_ >= len_ || peek() == TokenType::T_RIGHT_PARENTHESES) {
            t = std::make_shared<EpsilonNode>();
        } else {
            t = term();
        }

        auto rest = sub_exp();

        if (!rest) return t;
        return std::make_shared<PipeNode>(t, rest);
    }

    return nullptr;
}

std::shared_ptr<ASTNode> Parser::term() {
    if (pos_ >= len_) {
        throw std::runtime_error(
            "Parser: unexpected end of expression near position " +
            std::to_string(pos_)
        );
    }

    auto f  = factor();
    auto st = sub_term();

    if (st.kleene_prefix) {
        auto kf = std::make_shared<KleeneNode>(f);
        if (st.node) {
            return std::make_shared<ConcatNode>(kf, st.node);
        }
        return kf;
    }

    if (st.plus_prefix) {
        auto pf = std::make_shared<PlusNode>(f);
        if (st.node) {
            return std::make_shared<ConcatNode>(pf, st.node);
        }
        return pf;
    }

    if (st.ques_prefix) {
        auto qf = std::make_shared<QuestionNode>(f);
        if (st.node) {
            return std::make_shared<ConcatNode>(qf, st.node);
        }
        return qf;
    }

    if (!st.node) return f;
    return std::make_shared<ConcatNode>(f, st.node);
}

Parser::SubTermResult Parser::sub_term() {
    SubTermResult result;

    if (pos_ >= len_) return result;
    if (peek() == TokenType::T_PIPE) return result;
    if (peek() == TokenType::T_RIGHT_PARENTHESES) return result;

    if (peek() == TokenType::T_KLEENE_CLOSURE) {
        eat();
        result.kleene_prefix = true;

        if (pos_ >= len_ ||
            peek() == TokenType::T_PIPE ||
            peek() == TokenType::T_RIGHT_PARENTHESES) {
            return result;
        }

        auto f  = factor();
        auto st = sub_term();

        if (st.kleene_prefix) {
            auto kf = std::make_shared<KleeneNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(kf, st.node);
            } else {
                result.node = kf;
            }
        } else if (st.plus_prefix) {
            auto pf = std::make_shared<PlusNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(pf, st.node);
            } else {
                result.node = pf;
            }
        } else if (st.ques_prefix) {
            auto qf = std::make_shared<QuestionNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(qf, st.node);
            } else {
                result.node = qf;
            }
        } else if (!st.node) {
            result.node = f;
        } else {
            result.node = std::make_shared<ConcatNode>(f, st.node);
        }
        return result;
    }

    if (peek() == TokenType::T_PLUS) {
        eat();
        result.plus_prefix = true;

        if (pos_ >= len_ ||
            peek() == TokenType::T_PIPE ||
            peek() == TokenType::T_RIGHT_PARENTHESES) {
            return result;
        }

        auto f  = factor();
        auto st = sub_term();

        if (st.kleene_prefix) {
            auto kf = std::make_shared<KleeneNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(kf, st.node);
            } else {
                result.node = kf;
            }
        } else if (st.plus_prefix) {
            auto pf = std::make_shared<PlusNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(pf, st.node);
            } else {
                result.node = pf;
            }
        } else if (st.ques_prefix) {
            auto qf = std::make_shared<QuestionNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(qf, st.node);
            } else {
                result.node = qf;
            }
        } else if (!st.node) {
            result.node = f;
        } else {
            result.node = std::make_shared<ConcatNode>(f, st.node);
        }
        return result;
    }

    if (peek() == TokenType::T_QUESTION) {
        eat();
        result.ques_prefix = true;

        if (pos_ >= len_ ||
            peek() == TokenType::T_PIPE ||
            peek() == TokenType::T_RIGHT_PARENTHESES) {
            return result;
        }

        auto f  = factor();
        auto st = sub_term();

        if (st.kleene_prefix) {
            auto kf = std::make_shared<KleeneNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(kf, st.node);
            } else {
                result.node = kf;
            }
        } else if (st.plus_prefix) {
            auto pf = std::make_shared<PlusNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(pf, st.node);
            } else {
                result.node = pf;
            }
        } else if (st.ques_prefix) {
            auto qf = std::make_shared<QuestionNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(qf, st.node);
            } else {
                result.node = qf;
            }
        } else if (!st.node) {
            result.node = f;
        } else {
            result.node = std::make_shared<ConcatNode>(f, st.node);
        }
        return result;
    }

    if (peek() == TokenType::T_LITERAL ||
        peek() == TokenType::T_DOT ||
        peek() == TokenType::T_LEFT_BRACKET ||
        peek() == TokenType::T_CARET_BRACKET ||
        peek() == TokenType::T_CARET ||
        peek() == TokenType::T_DOLLAR ||
        peek() == TokenType::T_LEFT_PARENTHESES) {

        auto f  = factor();
        auto st = sub_term();

        if (st.kleene_prefix) {
            auto kf = std::make_shared<KleeneNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(kf, st.node);
            } else {
                result.node = kf;
            }
        } else if (st.plus_prefix) {
            auto pf = std::make_shared<PlusNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(pf, st.node);
            } else {
                result.node = pf;
            }
        } else if (st.ques_prefix) {
            auto qf = std::make_shared<QuestionNode>(f);
            if (st.node) {
                result.node = std::make_shared<ConcatNode>(qf, st.node);
            } else {
                result.node = qf;
            }
        } else if (!st.node) {
            result.node = f;
        } else {
            result.node = std::make_shared<ConcatNode>(f, st.node);
        }
        return result;
    }

    return result;
}

std::shared_ptr<CharClassNode> Parser::parse_char_class() {
    bool negated = false;

    if (peek() == TokenType::T_CARET_BRACKET) {
        eat();
        negated = true;
    } else if (peek() == TokenType::T_LEFT_BRACKET) {
        eat();
    } else {
        throw std::runtime_error("Parser: expected '[' or '[^'");
    }

    auto charclass = std::make_shared<CharClassNode>(negated);

    bool expect_range = false;
    char range_start = 0;

    while (pos_ < len_ && peek() != TokenType::T_RIGHT_BRACKET) {
        if (peek() == TokenType::T_LITERAL) {
            char c = tokens_[pos_].value[0];
            eat();

            if (expect_range) {
                for (char ch = range_start; ch <= c; ++ch)
                    charclass->chars.insert(ch);
                expect_range = false;
            } else if (pos_ < len_ && peek() == TokenType::T_DASH) {
                eat();
                if (peek() == TokenType::T_RIGHT_BRACKET || peek() == TokenType::T_DASH) {
                    charclass->chars.insert('-');
                    expect_range = false;
                } else if (peek() == TokenType::T_LITERAL) {
                    range_start = c;
                    expect_range = true;
                } else {
                    throw std::runtime_error("Parser: invalid character range");
                }
            } else {
                charclass->chars.insert(c);
            }
        }
        else if (peek() == TokenType::T_DASH) {
            eat();
            charclass->chars.insert('-');
        }
        else if (peek() == TokenType::T_DOT) {
            eat();
            charclass->chars.insert('.');
        }
        else {
            throw std::runtime_error("Parser: invalid character in class");
        }
    }

    if (peek() != TokenType::T_RIGHT_BRACKET) {
        throw std::runtime_error("Parser: unclosed character class");
    }
    eat();

    return charclass;
}

std::shared_ptr<ASTNode> Parser::factor() {
    if (pos_ >= len_) {
        throw std::runtime_error(
            "Parser: unexpected end near position " + std::to_string(pos_)
        );
    }

    if (peek() == TokenType::T_CARET) {
        eat();
        return std::make_shared<AnchorNode>(AnchorType::START);
    }

    if (peek() == TokenType::T_DOLLAR) {
        eat();
        return std::make_shared<AnchorNode>(AnchorType::END);
    }

    if (peek() == TokenType::T_DOT) {
        eat();
        return std::make_shared<WildcardNode>();
    }

    if (peek() == TokenType::T_LEFT_BRACKET || peek() == TokenType::T_CARET_BRACKET) {
        return parse_char_class();
    }

    if (peek() == TokenType::T_LITERAL) {
        std::string val = tokens_[pos_].value;
        eat();
        return std::make_shared<LiteralNode>(val);
    }

    if (peek() == TokenType::T_LEFT_PARENTHESES) {
        eat();
        if (peek() == TokenType::T_RIGHT_PARENTHESES) {
            eat();
            return std::make_shared<EpsilonNode>();
        }
        auto inner = exp();
        int group_id = ++capture_group_id_;
        if (peek() != TokenType::T_RIGHT_PARENTHESES) {
            throw std::runtime_error("Parser: missing closing ')'");
        }
        eat();
        return std::make_shared<CaptureGroupNode>(inner, group_id);
    }

    throw std::runtime_error(
        "Parser: unexpected token '" + tokens_[pos_].value +
        "' at position " + std::to_string(pos_ + 1)
    );
}

TokenType Parser::peek() {
    if (pos_ < len_) return tokens_[pos_].type;
    return TokenType::T_EPSILON;
}

void Parser::eat() {
    pos_++;
}
