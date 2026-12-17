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
bool isLeapYear(const int year) {
    if (year % 400 == 0)
    {
        return true;
    }
    else if (year % 100 == 0)
    {
        return false;
    }
    else if (year % 4 == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

int daysInMonth(const int year, const int month) {
    if (month == 2)
    {
        return isLeapYear(year) ? 29 : 28;
    }
    if(month <= 7) {
        return month % 2 == 0 ? 30 : 31;
    }
    else {
        return month % 2 == 0 ? 31 : 30;
    }
}
bool isValidMonth(const int month) {
    return 1 <= month && month <= 12;
}
bool isValidDay(const int year, const int month, const int day) {
    return daysInMonth(year, month) >= day && day >= 1;
}
// Следващите тестове са за низове в кавички, минуса и датата За минуса ще трябва едно решение: дали токенизаторът различава унарен от двоичен, или това го прави парсерът.
bool isValidDateTail(const int year,const std::string& dateTail)
{
    std::size_t size = 6;
    for(std::size_t i = 0; i < size; ++i) 
    {
        if (i % 3 == 0) // 0 или 3
        {
            if (dateTail[i] != '-')
                return false;
        }
        else {
            if(!isDigit(dateTail[i]))
                return false;
        }
    }
    int month = std::stoi(dateTail.substr(1, 2));
    int day = std::stoi(dateTail.substr(4, 2));
    if(!isValidMonth(month) || !isValidDay(year, month, day)) {
        return false;
    }
    return true;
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
                throw std::invalid_argument("unexpected token: " + tokenText);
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
            throw std::invalid_argument("unexpected character: " + c);
        }
        tokens.push_back({tokenType, tokenText});
        }

    return tokens;
}