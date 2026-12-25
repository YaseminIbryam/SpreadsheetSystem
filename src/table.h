#pragma once
#include <map>
#include <vector>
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
    std::vector<CellAddress> addressesIn(const CellAddress &begin, const CellAddress &end) const;
};
