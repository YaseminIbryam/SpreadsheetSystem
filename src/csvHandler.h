#include <string_view>
#include <vector>
#include <string>
#include "table.h"

std::vector<std::string> splitCsvLine(const std::string &line);

void cmdSave(const Table &table, std::string_view path);

void cmdLoad(Table &table, std::string_view path);