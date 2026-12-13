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
    
    bool operator==(const Token& other) const{
        return this->type == other.type && this->text == other.text;
    }
    Token& operator=(const Token& other) {
        if(*this == other) {
            return *this;
        }
        this->text = other.text;
        this->type = other.type;
        return *this;
    }
};

std::vector<Token> tokenize(const std::string &input);