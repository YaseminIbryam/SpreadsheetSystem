#include "table.h"
void Table::setValue(const CellAddress &address, Value value) {
    // setValue с празна Value изтрива клетката - още не е направено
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