#pragma once
#include <string>
#include <vector>

enum class TokenType
{
    Number,
    String,
    Bool,
    Date,
    Operator,
    Function,
    Address,
    LeftParen,
    RightParen,
    Semicolon
};

struct Token
{
    TokenType type;
    std::string text;
};

std::vector<Token> tokenize(const std::string &input);