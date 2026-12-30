#include "commands.h"
#include "chars.h"
#include <stdexcept>
#include <algorithm>
#include "csvHandler.h"

namespace 
{
    std::string cellText(const Table &table, const CellAddress &address, bool showValues)
    {
        if (showValues)
        {
            try
            {
                return table.get(address).toString();
            }
            catch (const std::runtime_error &)
            {
                return "#ERR";
            }
        }
        return table.textOf(address);
    }
    
    void columnWidths(std::map<unsigned long long, std::size_t> &widths, const std::map<CellAddress, std::string> &texts)
    {
        for (const auto &entry : texts)
        {
            std::size_t &width = widths[entry.first.col];
            width = std::max(width, entry.second.size());
        }
        for (auto &column : widths)
        {
            column.second = std::max(column.second, columnName(column.first).size());
        }
    }
    std::vector<std::vector<unsigned long long>> subtablesForColumns(const std::map<unsigned long long, std::size_t> &widthsCols, std::size_t labelWidth, std::size_t screenWidth, std::size_t separatorSize)
    {
        std::vector<std::vector<unsigned long long>> groups = {};
        std::vector<unsigned long long> currGroup = {};
        std::size_t used = labelWidth;
        for (const auto &col : widthsCols)
        {
            std::size_t needed = separatorSize + col.second;
            if (!currGroup.empty() && used + needed > screenWidth)
            {
                groups.push_back(std::move(currGroup)); // само за да не се копира
                currGroup.clear();
                used = labelWidth;
            }
            currGroup.push_back(col.first);
            used += needed;
        }
        groups.push_back(std::move(currGroup));
        return groups;
    }
    std::string formatChunk(const std::vector<unsigned long long> &cols, const std::map<unsigned long long, std::size_t> &widthsCols, const std::map<CellAddress, std::string> &texts, std::size_t labelWidth, const std::set<unsigned long long> &rows, const std::string &separator)
    {
        std::vector<std::string> lines;
        std::string currLine;
        currLine.append(labelWidth, ' ');
        for (const auto &col : cols)
        {
            currLine.append(separator);
            std::string name = columnName(col);
            currLine.append(name);
            std::size_t remain = widthsCols.at(col) - name.size();
            currLine.append(remain, ' ');
        }
        rtrim(currLine);
        lines.push_back(std::move(currLine));
        currLine.clear();
        for (const unsigned long long &row : rows)
        {
            std::string rowText = std::to_string(row);
            currLine.append(rowText);
            currLine.append(labelWidth - rowText.size(), ' ');
            for (const auto &col : cols)
            {
                currLine.append(separator);
                CellAddress address = {row, col};
                auto it = texts.find(address);
                if (it == texts.end())
                {
                    currLine.append(widthsCols.at(col), ' ');
                }
                else
                {
                    const std::string &text = it->second;
                    currLine.append(text);
                    currLine.append(widthsCols.at(col) - text.size(), ' ');
                }
            }
            rtrim(currLine);
            lines.push_back(std::move(currLine));
            currLine.clear();
        }
        return join(lines, "\n");
    }
    std::string cmdPrint(const Table &table, std::string_view &line)
    {
        std::string selector = upperStr(std::string(nextWord(line)));
        std::string last = upperStr(std::string(nextWord(line)));
        std::string afterLast = std::string(nextWord(line));
        if (!afterLast.empty())
        {
            throw std::invalid_argument("Usage: PRINT VAL/EXPR <ref>/ALL");
        }
        std::string res;
        if (selector == "VAL")
        {
            if (last == "ALL")
            {
                return formatTable(table, true);
            }
            CellAddress a = toCellAddress(last);
            return cellText(table, a, true);
        }
        else if (selector == "EXPR")
        {
            if (last == "ALL")
            {
                return formatTable(table, false);
            }
            CellAddress a = toCellAddress(last);
            return cellText(table, a, false);
        }
        else
        {
            throw std::invalid_argument("Usage: PRINT VAL/EXPR <ref>/ALL");
        }
    }

    void cmdSet(Table &table, std::string_view &line)
    {
        std::string_view addressWord = nextWord(line);
        line = trimView(line);
        if (addressWord.empty() || line.empty())
            throw std::invalid_argument("Usage: SET <ref> <expr>");
        table.set(toCellAddress(std::string(addressWord)), std::string(line));
    }

    std::string run(Table &table, const std::string &line)
    {
        std::string_view rest = line;
        std::string command = upperStr(std::string(nextWord(rest)));
        if (command.empty())
            return "";
        else if (command == "SET")
        {
            cmdSet(table, rest);
            return "";
        }
        else if (command == "PRINT")
        {
            return cmdPrint(table, rest);
        }
        else if (command == "SAVE")
        {
            // запазва съдържанието на таблицата във файла
            cmdSave(table, rest);
            return "";
        }
        else if (command == "LOAD")
        {
            // заменя цялото съдържание на таблицата от файла
            cmdLoad(table, rest);
            return "";
        }
        else
        {
            throw std::invalid_argument(command + " is not a valid command!");
        }
    }
}



std::string execute(Table &table, const std::string &line)
{
    try
    {
        return run(table, line);
    }
    catch (const std::exception &e)
    {
        return std::string("Error: ") + e.what();
    }
}

std::string formatTable(const Table &table, bool showValues, std::size_t screenWidth)
{
    std::vector<CellAddress> addresses = table.addresses();
    if(addresses.empty()) {
        return "";
    }
    std::map<CellAddress, std::string> texts;
    std::set<unsigned long long> rows;
    for(const CellAddress& address : addresses) {
        rows.insert(address.row);
        texts[address] = cellText(table, address, showValues);
    }
    std::map<unsigned long long, std::size_t> widthsCols;
    columnWidths(widthsCols, texts);
    std::size_t firstColWidth = std::to_string(*rows.rbegin()).size();
    const std::string separator = " | ";
    std::vector<std::vector<unsigned long long>> separatedTables = subtablesForColumns(widthsCols, firstColWidth, screenWidth, separator.size());
    std::vector<std::string> chunks;
    for (const auto &group : separatedTables)
        chunks.push_back(formatChunk(group, widthsCols, texts, firstColWidth, rows, separator));
    return join(chunks, "\n\n");
}