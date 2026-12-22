#include "tokenizer.h"
#include <stdexcept>
#include "chars.h"
#include "date.h"

bool isAddress(const std::string &str)
{
    std::size_t letters = 0;
    while (isLetter(str[letters]))
    {
        ++letters;
    }
    std::size_t digits = letters;
    while (isDigit(str[digits]))
    {
        ++digits;
    }
    if (digits < str.size())
    {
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
        if(isDigit(c))
            {
                tokenText += c;
                while (++i < size && isDigit(input[i]))
                {
                    tokenText += input[i];
                }
                bool isDate = false;
                if (tokenText.size() == 4 &&
                    (i + 6 == size || i + 6 < size && !isDigit(input[i + 6])) &&
                    input[i] == '-')
                {
                    std::string dateTail = input.substr(i, 6);
                    if (isValidDateTail(std::stoi(tokenText), dateTail))
                    {
                        tokenText += dateTail;
                        i += 6;
                        isDate = true;
                    }
                }
                else if (i + 1 < size && input[i] == '.' && isDigit(input[i + 1]))
                {
                    ++i;
                    tokenText += '.';
                    tokenText += input[i];
                    while (++i < size && isDigit(input[i]))
                    {
                        tokenText += input[i];
                    }
                }
                tokenType = isDate ? TokenType::Date : TokenType::Number;
            }
        else if (isLetter(c))
        {
            tokenText += upper(c);
            while (++i < size && (isLetter(input[i]) || isDigit(input[i])))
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
                throw std::invalid_argument("Unexpected token! Couldn't recognize the token: " + tokenText + " at position " + std::to_string(i));
            }
        }
        else if( c == '"') {
            while (++i < size && input[i] != '"')
            {
                tokenText += input[i];
            }
            if(i == size) {
                throw std::invalid_argument("Missing closing quote (\")");
            }
            else {
                tokenType = TokenType::String;
                ++i;
            }
        }
        else if(isOperator(c)) {
            tokenText = c;
            tokenType = TokenType::Operator;
            ++i;
        }
        else if(c == '!' && i + 1 < size && input[i + 1] == '=') { // За !=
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
            throw std::invalid_argument("Unexpected character: '" + std::string(1,c) + "' at position " + std::to_string(i));
        }
        tokens.push_back({tokenType, tokenText});
        }

    return tokens;
}