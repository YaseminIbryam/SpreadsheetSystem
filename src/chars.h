#pragma once
inline bool isDigit(const char ch)
{
    return '0' <= ch && ch <= '9';
}

inline bool isLetter(const char ch)
{
    return 'A' <= ch && ch <= 'Z' || 'a' <= ch && ch <= 'z';
}

inline char upper(const char ch)
{
    if ('a' <= ch && ch <= 'z')
    {
        return ch - 32;
    }
    return ch;
}
inline bool isOperator(const char ch)
{
    return ch == '<' ||
           ch == '>' ||
           ch == '=' ||
           ch == '+' ||
           ch == '-' ||
           ch == '/' ||
           ch == '*' ||
           ch == '^';
}

inline std::string upperStr(std::string s)
{
    for (char &ch : s)
    {
        ch = upper(ch);
    }
    return s;
}