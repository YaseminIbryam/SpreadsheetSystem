#include "table.h"
#include <string>
#include <map>
#include <set>

std::string execute(Table &table,const std::string &line);
std::string formatTable(const Table &table, bool showValues, std::size_t screenWidth = 80);