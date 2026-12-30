#include "chars.h"
bool isDigit(const char ch)
{
    return '0' <= ch && ch <= '9';
}

bool isLetter(const char ch)
{
    return 'A' <= ch && ch <= 'Z' || 'a' <= ch && ch <= 'z';
}

char upper(const char ch)
{
    if ('a' <= ch && ch <= 'z')
    {
        return ch - 32;
    }
    return ch;
}
bool isOperator(const char ch)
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

std::string upperStr(std::string s)
{
    for (char &ch : s)
    {
        ch = upper(ch);
    }
    return s;
}

bool isBlank(char c)
{
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

std::string_view trimView(std::string_view sv) noexcept
{
    const std::size_t first = sv.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos)
    {
        return std::string_view{};
    }

    const std::size_t last = sv.find_last_not_of(" \t\r\n");
    const std::size_t length = last - first + 1;
    return sv.substr(first, length);
}

void rtrim(std::string &line)
{
    line.erase(line.find_last_not_of(' ') + 1);
}
std::string join(const std::vector<std::string> &parts, const std::string &separator)
{
    std::string result;
    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        if (i > 0)
            result += separator;
        result += parts[i];
    }
    return result;
}

std::string_view nextWord(std::string_view &rest) noexcept
{
    rest = trimView(rest);
    const std::size_t end = rest.find_first_of(" \t");
    const std::string_view word = rest.substr(0, end);
    if (end == std::string_view::npos)
        rest = {};
    else
        rest.remove_prefix(end);
    rest = trimView(rest);
    return word;
}