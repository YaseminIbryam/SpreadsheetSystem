#include "table.h"
#include <algorithm>
void Table::setValue(const CellAddress &address, Value value) {
    if (value.isEmpty())
        cells.erase(address);
    else
        cells[address] = value;
}
Value Table::get(const CellAddress &address) const {
    auto it = cells.find(address);
    if (it == cells.end()) {
        return Value();
    }
    return it->second;
}

std::size_t Table::size() const {
    return cells.size();
}

std::vector<CellAddress> Table::addressesIn(const CellAddress &begin, const CellAddress &end) const
{
    const unsigned long long top = std::min(begin.row, end.row);
    const unsigned long long bottom = std::max(begin.row, end.row);
    const unsigned long long left = std::min(begin.col, end.col);
    const unsigned long long right = std::max(begin.col, end.col);
    std::vector<CellAddress> nonEmpty = {};
    for (auto it = cells.lower_bound(CellAddress{top, left}); it != cells.end() && it->first.row <= bottom; ++it)
    {
        if(left <= it->first.col && it->first.col <= right) {
            nonEmpty.push_back(it->first);
        }
    }
    return nonEmpty;
}