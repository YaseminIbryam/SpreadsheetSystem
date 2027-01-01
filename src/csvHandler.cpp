#include "csvHandler.h"
#include "textHelpers.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

namespace 
{
    std::string extractPathName(std::string_view path)
    {
        if (path.front() == '"')
        {
            if (path.size() >= 2 && path.back() == '"')
            {
                path.remove_prefix(1);
                path.remove_suffix(1);
            }
            else
            {
                throw std::invalid_argument("Expected closing quote '\"'");
            }
        }
        return std::string(path);
    }
}


void cmdSave(const Table &table, std::string_view path)
{
    path = trimView(path);
    if (path.empty())
        throw std::invalid_argument("Usage: SAVE file");
    std::string pathStr = extractPathName(path);
    std::vector<CellAddress> addresses = table.addresses();
    if (addresses.empty())
        return;
    unsigned long long maxRow = 0, maxCol = 0;
    for (const CellAddress &address : addresses)
    {
        maxRow = std::max(address.row, maxRow);
        maxCol = std::max(address.col, maxCol);
    }
    const unsigned long long maxCells = 1000000; // граница за максимум клетки - може да се смени
    if (maxRow > maxCells / maxCol)
    {
        throw std::invalid_argument("Table is too large to save as CSV");
    }

    std::ofstream file(pathStr);
    if (!file) {
        throw std::runtime_error("Cannot open " + pathStr);
    }
   
    std::vector<std::string> fields(maxCol);
    unsigned long long currRow = 1;
    for (const CellAddress &address : addresses) {
        while (currRow < address.row) {
            file << join(fields, ";");
            file << '\n';
            for(std::string& str: fields) {
                str.clear();
            }
            ++currRow;
        }
        fields[address.col - 1] = table.textOf(address);
    }
    file << join(fields, ";") << '\n';
    if (!file)
        throw std::runtime_error("Cannot write " + pathStr);
}

std::vector<std::string> splitCsvLine(const std::string &line)
{
    bool quotes = false;
    int brackets = 0;
    std::vector<std::string> fields;
    std::string field;
    for (const char &ch : line)
    {
        if (ch == '"')
        {
            quotes = !quotes;
        }
        else if (quotes)
        {
        }
        else if (ch == '(')
        {
            ++brackets;
        }
        else if (ch == ')' && brackets > 0)
        {
            --brackets;
        }
        else if (brackets > 0)
        {
        }
        else if (ch == ';')
        {
            fields.push_back(std::string(trimView(field)));
            field.clear();
            continue;
        }
        field += ch;
    }
    fields.push_back(std::string(trimView(field)));
    return fields;
}

void cmdLoad(Table &table, std::string_view path)
{
    path = trimView(path);
    if (path.empty())
        throw std::invalid_argument("Usage: LOAD file");
    std::string pathStr = extractPathName(path);
    std::ifstream file(pathStr);
    if (!file)
    {
        throw std::runtime_error("Cannot open " + pathStr);
    }
    Table loaded;
    std::string line;
    std::vector<std::string> splitLine;
    unsigned long long currRow = 1;
    while (std::getline(file, line))
    {
        splitLine = splitCsvLine(line);
        for(unsigned long long i = 0; i < splitLine.size(); ++i) {
            try
            {
                loaded.set({currRow, i + 1}, splitLine[i]);
            }
            catch (const std::exception &e)
            {
                throw std::invalid_argument("line " + std::to_string(currRow) + ", column " + columnName(i + 1) + ": " + e.what());
            }
        }
        ++currRow;
    }
    if (!file.eof())
        throw std::runtime_error("Cannot read " + pathStr);
    table = std::move(loaded);
}