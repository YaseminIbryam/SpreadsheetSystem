#include "tokenizer.h"
#include <stdexcept>

bool isDigit(const char ch) {
    return '0' <= ch && ch <= '9';
}

bool isLetter(const char ch) {
    return 'A' <= ch && ch <= 'Z' || 'a' <= ch && ch <= 'z';
}

char upper(const char ch) {
    if ('a' <= ch && ch <= 'z') {
        return ch - 32;
    }
    return ch;
}

//don't forget !=
bool isOperator(const char ch) {
    return ch == '<' || 
    ch == '>' || 
    ch == '=' || 
    ch == '+' ||
    ch == '-' ||
    ch == '/' ||
    ch == '*' ||
    ch == '^';
}



// TokenType& getTokenType(const std::string& text) {
//     if(text == "")
// }
bool isAddress(const std::string& str) {
    std::size_t letters = 0;
    while(isLetter(str[letters])) {
        ++letters;
    }
    std::size_t digits = letters;
    while(isDigit(str[digits])) {
        ++digits;
    }
    if(digits < str.size()) {
        return false;
    }
    digits -= letters;
    return digits && letters;
}



std::vector<Token> tokenize(const std::string &input)
{
    std::vector<Token> tokens;
    std::size_t i = 0;
    std::size_t size = input.size();
    while(i < size) {
        std::string tokenText = "";
        TokenType tokenType;
        char c = input[i];
        if(c == ' ') {
            ++i;
            continue;
        }
        if(isDigit(c)) {
            tokenText += c;
            while(++i < size && isDigit(input[i])) {
                tokenText += input[i];
            }
            if (i < size - 1 && input[i] == '.' && isDigit(input[++i]))
            {
                tokenText += '.';
                tokenText += input[i];
                while (++i < size && isDigit(input[i]))
                {
                    tokenText += input[i];
                }
            }
            tokenType = TokenType::Number;
        }
        else if (isLetter(c))
        {
            tokenText += upper(c);
            while (++i < size && isLetter(input[i]) || isDigit(input[i]))
            {
                tokenText += upper(input[i]);
            }
            if(isAddress(tokenText)) {
                tokenType = TokenType::Address;
            }
            else if(tokenText == "TRUE" || tokenText  == "FALSE") {
                tokenType = TokenType::Bool;
            }
            else if(i < size && input[i] == '(') {
                tokenType = TokenType::Function;
            }
            else {
                throw std::invalid_argument("unexpected token: " + tokenText);
            }
        }
        else if(isOperator(c)) {
            tokenText = c;
            tokenType = TokenType::Operator;
            ++i;
        }
        else if(c == '!' && i < size - 1 && input[i + 1] == '=') {
            tokenText = "!=";
            tokenType = TokenType::Operator;
            i += 2;
        }
        else if(c == '"') {
            tokenText += c;
            while (++i < size && input[i] != '"') {
                tokenText += input[i];
            }
            tokenType = TokenType::String;
        }
        else if(c == ')') {
            tokenText = c;
            tokenType = TokenType::RightParen;
            ++i;
        }
        else if (c == '(')
        {
            tokenText = c;
            tokenType = TokenType::LeftParen;
            ++i;
        }
        else if(c == ';') {
            tokenText = c;
            tokenType = TokenType::Semicolon;
            ++i;
        }
        else
        {
            throw std::invalid_argument("unexpected character: " + c);
        }
        tokens.push_back({tokenType, tokenText});
    }

    return tokens;
}