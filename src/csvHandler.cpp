#include "csvHandler.h"
#include "chars.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::string extractPathName(std::string_view path) {
    if (path.front() == '"') {
        if (path.size() >= 2 && path.back() == '"')
        {
            path.remove_prefix(1);
            path.remove_suffix(1);
        }
        else {
            throw std::invalid_argument("Expected closing backet '\"'");
        }
    }
    return std::string(path);
}

void cmdSave(const Table &table, std::string_view &path)
{
    path = trimView(path);
    if (path.empty())
        throw std::invalid_argument("Usage: SAVE file");
    std::string pathStr = extractPathName(path);
    std::ofstream file(pathStr);
    if (!file) {
        std::runtime_error("Cannot open " + pathStr);
    }
    std::vector<CellAddress> addresses = table.addresses();
    //може би няма нужда да проверявам за размера ако е твърде голямо и отнема твърде много време потребителя да му мисли и да не прави големи таблици, пък ако вече има голяма таблица в системата е логично тя да може да се запази като csv файл
    // unsigned long long maxRow = addresses.back().row;
    unsigned long long maxCol = 0;
    for (const CellAddress& address : addresses) {
        maxCol = std::max(address.col, maxCol);
    }
    std::vector<std::string> fields(maxCol);
    unsigned long long currRow = 1;
    // std::string result;
    for (const CellAddress &address : addresses) {
        while (currRow < address.row) {
            // result += join(fields, ";");
            // result += '\n';
            file << join(fields, ";");
            file << '\n';
            for(std::string& str: fields) {
                str.clear();
            }
            ++currRow;
        }
        fields[address.col - 1] = table.textOf(address);
    }
    // result += join(fields, ";");
    file << join(fields, ";");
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
            fields.push_back(std::move(field));
            field.clear();
            continue;
        }
        else if (std::isspace(static_cast<unsigned char>(ch)))
        {
            continue;
        }
        field += ch;
    }
    fields.push_back(std::move(field));
    return fields;
}

void cmdLoad(Table &table, std::string_view &path)
{
    path = trimView(path);
    if (path.empty())
        throw std::invalid_argument("Usage: LOAD file");
    std::string pathStr = extractPathName(path);
    std::ifstream file(pathStr);
    if (!file)
    {
        std::runtime_error("Cannot open " + pathStr);
    }
    Table loaded;
    std::string line;
    std::vector<std::string> splitLine;
    unsigned long long currRow = 0;
    while (std::getline(file, line))
    {
        splitLine = splitCsvLine(line);
        for(unsigned long long i = 0; i < splitLine.size(); ++i) {
            loaded.set({currRow, i + 1}, splitLine[i]);
        }
        ++currRow;
    }
    table = std::move(loaded);
}