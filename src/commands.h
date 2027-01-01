#include "table.h"
#include <string>
#include <map>
#include <set>

std::string execute(Table &table,const std::string &line);

// форматира таблицата за извеждане на екрана - използва се за командата PRINT въведена от потребителя
// screenWidth определя ширината на една подтаблица и може да се смени
std::string formatTable(const Table &table, bool showValues, std::size_t screenWidth = 80);