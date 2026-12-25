#pragma once
#include <string>
#include "value.h"

class Table;

Value calculate(const std::string &expression, const Table &table);