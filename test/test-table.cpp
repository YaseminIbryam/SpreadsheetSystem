#include "table.h"
#include "calculator.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("table: a reference reads a value from the table")
{
    Table table;
    table.setValue(toCellAddress("A1"), Value::number(5));
    REQUIRE(calculate("A1+2", table).toNumber() == 7);
}
TEST_CASE("table: setting a cell twice keeps the latest value")
{
    Table table;
    table.setValue(toCellAddress("A1"), Value::number(5));
    table.setValue(toCellAddress("A1"), Value::number(10));
    REQUIRE(calculate("A1", table).toNumber() == 10);
}