#include "tokenizer.h"
#include <stdexcept>

bool isDigit(const char ch) {
    return '0' <= ch && ch <= '9';
}

bool isLetter(const char ch) {
    return 'a' <= ch && ch <= 'z' || 'A' <= ch && ch <= 'Z';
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
        else
        {
            throw std::invalid_argument("unexpected character");
        }
        tokens.push_back({tokenType, tokenText});
    }

    return tokens;
}