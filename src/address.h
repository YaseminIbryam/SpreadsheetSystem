#pragma once
#include <string>


struct CellAddress
{
    unsigned long long row;
    unsigned long long col;
    bool operator<(const CellAddress& other) const;
    bool operator==(const CellAddress& other) const;
};
bool isAddress(const std::string &str);

CellAddress toCellAddress(const std::string &text);

std::string columnName(unsigned long long col);

