#include "address.h"
#include "textHelpers.h"
#include <stdexcept>
#include <algorithm>

namespace
{
    bool splitAddress(const std::string &s, std::size_t &letters, std::size_t &digits)
    {
        std::size_t i = 0;
        while (i < s.size() && isLetter(s[i]))
            ++i;
        letters = i;
        while (i < s.size() && isDigit(s[i]))
            ++i;
        digits = i - letters;
        return letters > 0 && digits > 0 && i == s.size();
    }
}

bool CellAddress::operator<(const CellAddress &other) const
{
    if (row != other.row)
    {
        return row < other.row;
    }
    else
    {
        return col < other.col;
    }
}

bool CellAddress::operator==(const CellAddress &other) const 
{
    return row == other.row && col == other.col;

}

bool isAddress(const std::string &s)
{
    std::size_t letters = 0, digits = 0;
    return splitAddress(s, letters, digits);
}
CellAddress toCellAddress(const std::string &text)
{
    std::size_t digitsCount = 0;
    std::size_t lettersCount = 0;
    if(!splitAddress(text, lettersCount, digitsCount)) {
        throw std::invalid_argument("Expected address! Got :" + text);
    }
    if (lettersCount > 13) {
        throw std::invalid_argument("Address column too long: Expected <=13, got :" + std::to_string(lettersCount));
    }
    if (digitsCount > 19)
    {
        throw std::invalid_argument("Address row too long: Expected <=19, got :" + std::to_string(digitsCount));
    }
    CellAddress cell{0, 0};
    for (std::size_t i = 0; i < lettersCount; ++i)
    {
        cell.col = cell.col * 26 + upper(text[i]) - 'A' + 1;
    }
    cell.row = std::stoull(text.substr(lettersCount));
    if (cell.row == 0)
        throw std::invalid_argument("Row numbers start at 1, got '" + text + "'");
    return cell;
}

std::string columnName(unsigned long long col) {
    std::string name;
    while (col > 0)
    {
        --col;
        name += static_cast<char>('A' + col % 26);
        col /= 26;
    }
    std::reverse(name.begin(), name.end());
    return name;
}

