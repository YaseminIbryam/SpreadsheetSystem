#pragma once
#include <string>
#include "value.h"

class Table;
// ползва се за тестове
Value calculate(const std::string &expression, const Table &table);