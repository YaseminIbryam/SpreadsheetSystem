#pragma once
#include <map>
#include <utility>
#include "address.h"
#include "value.h"

class Table
{
private:
    std::map<CellAddress, Value> cells;
public:
    void setValue(const CellAddress &address, Value value);
    Value get(const CellAddress &address) const;
    std::size_t size() const;
};