#include "table.h"
void Table::setValue(const CellAddress &address, Value value) {
    cells[address] = value;
}
Value Table::get(const CellAddress &address) const {
    auto it = cells.find(address);
    if (it == cells.end()) {
        return Value();
    }
    return it->second;
}