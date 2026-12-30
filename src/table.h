#pragma once
#include <map>
#include <vector>
#include <memory>
#include <string>
#include "address.h"
#include "value.h"
#include "node.h"
#include <set>

struct Cell
{
    std::string text;
    std::unique_ptr<Node> tree = nullptr;
};

class Table
{
private:
    std::map<CellAddress, Cell> cells;
    mutable std::set<CellAddress> evaluating;

public : 
    void setValue(const CellAddress &address, Value value);
    Value get(const CellAddress &address) const;
    std::size_t size() const;
    std::vector<CellAddress> addressesIn(const CellAddress &begin, const CellAddress &end) const;
    void set(const CellAddress & address, const std::string &text);
    std::string textOf(const CellAddress &address) const;
    std::vector<CellAddress> addresses() const;
};
