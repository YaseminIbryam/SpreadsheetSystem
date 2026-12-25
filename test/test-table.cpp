#include "table.h"
#include "value.h"
#include "calculator.h"
#include <catch2/catch_test_macros.hpp>
#include "address.h"

namespace
{
    CellAddress at(const std::string &text) { return toCellAddress(text); }
}
TEST_CASE("table: a reference reads a value from the table")
{
    Table table;
    table.setValue(at("A1"), Value::number(5));
    REQUIRE(calculate("A1+2", table).toNumber() == 7);
}
TEST_CASE("table: setting a cell twice keeps the latest value")
{
    Table table;
    table.setValue(at("A1"), Value::number(5));
    table.setValue(at("A1"), Value::number(10));
    REQUIRE(calculate("A1", table).toNumber() == 10);
}

TEST_CASE("table: an unknown address is empty")
{
    Table table;
    REQUIRE(table.get(at("A1")).isEmpty());
    REQUIRE(table.get(at(std::string(11, 'Z') + std::string(10, '9'))).isEmpty());
    REQUIRE(table.size() == 0);
}

TEST_CASE("table: a stored value keeps its type")
{
    Table table;
    table.setValue(at("A1"), Value::number(5));
    table.setValue(at("A2"), Value::text("hi"));
    table.setValue(at("A3"), Value::boolean(true));
    table.setValue(at("A4"), Value::date(19266));
    REQUIRE(table.get(at("A1")).type() == ValueType::Number);
    REQUIRE(table.get(at("A1")).toNumber() == 5);
    REQUIRE(table.get(at("A2")).type() == ValueType::Text);
    REQUIRE(table.get(at("A2")).toString() == "hi");
    REQUIRE(table.get(at("A3")).type() == ValueType::Bool);
    REQUIRE(table.get(at("A3")).toBool() == true);
    REQUIRE(table.get(at("A4")).type() == ValueType::Date);
    REQUIRE(table.get(at("A4")).toDate().days == 19266);
    REQUIRE(table.size() == 4);
}

TEST_CASE("table: setting a cell again replaces the value")
{
    Table table;
    table.setValue(at("A1"), Value::number(5));
    table.setValue(at("A1"), Value::number(10));
    REQUIRE(table.get(at("A1")).toNumber() == 10);
    REQUIRE(table.size() == 1);
}

TEST_CASE("table: row and column are not mixed up")
{
    Table table;
    table.setValue(at("B1"), Value::number(1)); // колона 2, ред 1
    table.setValue(at("A2"), Value::number(2)); // колона 1, ред 2
    REQUIRE(table.get(at("B1")).toNumber() == 1);
    REQUIRE(table.get(at("A2")).toNumber() == 2);
    REQUIRE(table.get(at("A1")).isEmpty());
    REQUIRE(table.get(at("B2")).isEmpty());
}

TEST_CASE("table: neighbouring cells are independent")
{
    Table table;
    table.setValue(at("B2"), Value::number(7));
    REQUIRE(table.get(at("A2")).isEmpty());
    REQUIRE(table.get(at("C2")).isEmpty());
    REQUIRE(table.get(at("B1")).isEmpty());
    REQUIRE(table.get(at("B3")).isEmpty());
}

TEST_CASE("table: setting an empty value clears the cell")
{
    Table table;
    table.setValue(at("BNM1"), Value::number(5));
    table.setValue(at("BNM1"), Value());
    REQUIRE(table.get(at("BNM1")).isEmpty());
    REQUIRE(table.size() == 0);
}

TEST_CASE("table: reading does not create cells")
{
    Table table;
    table.get(at("A1"));
    table.get(at("B7"));
    REQUIRE(table.size() == 0);
}

TEST_CASE("table: the largest addresses work")
{
    Table table;
    const std::string big = std::string(11, 'Z') + std::string(10, '9');
    const std::string biggest = std::string(13, 'Z') + std::string(19, '9');
    table.setValue(at(big), Value::number(1));
    table.setValue(at(biggest), Value::number(2));
    REQUIRE(table.get(at(big)).toNumber() == 1);
    REQUIRE(table.get(at(biggest)).toNumber() == 2);
    REQUIRE(table.get(at("A1")).isEmpty());
    REQUIRE(table.size() == 2);
}

TEST_CASE("table: get works on a const table")
{
    Table table;
    table.setValue(at("A1"), Value::number(5));
    const Table &view = table;
    REQUIRE(view.get(at("A1")).toNumber() == 5);
}

TEST_CASE("Table::addressesIn: ranges, ordering, and bounds")
{
    Table table;
    table.setValue(toCellAddress("A1"), Value::number(1));
    table.setValue(toCellAddress("A2"), Value::number(2));
    table.setValue(toCellAddress("B1"), Value::number(3));
    table.setValue(toCellAddress("C3"), Value::number(9));

    std::vector<CellAddress> ab = {toCellAddress("A1"), toCellAddress("B1"), toCellAddress("A2")};
    REQUIRE(table.addressesIn(toCellAddress("A1"), toCellAddress("B2")) == ab);
    REQUIRE(table.addressesIn(toCellAddress("B2"), toCellAddress("A1")) == ab);
    REQUIRE(table.addressesIn(toCellAddress("A2"), toCellAddress("B1")) == ab);
    REQUIRE(table.addressesIn(toCellAddress("A1"), toCellAddress("A1")) == std::vector<CellAddress>{toCellAddress("A1")});
    REQUIRE(table.addressesIn(toCellAddress("D1"), toCellAddress("E2")).empty());
    REQUIRE(table.addressesIn(toCellAddress("A1"), toCellAddress("ZZZZZZZZZZZ9999999999")).size() == 4);
}