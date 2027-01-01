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
    table.set(at("A1"), "5");
    REQUIRE(calculate("A1+2", table).toNumber() == 7);
}

TEST_CASE("table: setting a cell twice keeps the latest value")
{
    Table table;
    table.set(at("A1"), "5");
    table.set(at("A1"), "10");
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
    table.set(at("A1"), "5");
    table.set(at("A2"), "\"hi\"");
    table.set(at("A3"), "TRUE");
    table.set(at("A4"), "2022-10-01");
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
    table.set(at("A1"), "5");
    table.set(at("A1"), "10");
    REQUIRE(table.get(at("A1")).toNumber() == 10);
    REQUIRE(table.size() == 1);
}

TEST_CASE("table: row and column are not mixed up")
{
    Table table;
    table.set(at("B1"), "1"); // колона 2, ред 1
    table.set(at("A2"), "2"); // колона 1, ред 2
    REQUIRE(table.get(at("B1")).toNumber() == 1);
    REQUIRE(table.get(at("A2")).toNumber() == 2);
    REQUIRE(table.get(at("A1")).isEmpty());
    REQUIRE(table.get(at("B2")).isEmpty());
}

TEST_CASE("table: neighbouring cells are independent")
{
    Table table;
    table.set(at("B2"), "7");
    REQUIRE(table.get(at("A2")).isEmpty());
    REQUIRE(table.get(at("C2")).isEmpty());
    REQUIRE(table.get(at("B1")).isEmpty());
    REQUIRE(table.get(at("B3")).isEmpty());
}

TEST_CASE("table: setting an empty value clears the cell")
{
    Table table;
    table.set(at("BNM1"), "5");
    table.set(at("BNM1"), "");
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
    table.set(at(big), "1");
    table.set(at(biggest), "2");
    REQUIRE(table.get(at(big)).toNumber() == 1);
    REQUIRE(table.get(at(biggest)).toNumber() == 2);
    REQUIRE(table.get(at("A1")).isEmpty());
    REQUIRE(table.size() == 2);
}

TEST_CASE("table: get works on a const table")
{
    Table table;
    table.set(at("A1"), "5");
    const Table &view = table;
    REQUIRE(view.get(at("A1")).toNumber() == 5);
}

TEST_CASE("Table::addressesIn: ranges, ordering, and bounds")
{
    Table table;
    table.set(toCellAddress("A1"), "1");
    table.set(toCellAddress("A2"), "2");
    table.set(toCellAddress("B1"), "3");
    table.set(toCellAddress("C3"), "9");

    std::vector<CellAddress> ab = {toCellAddress("A1"), toCellAddress("B1"), toCellAddress("A2")};
    REQUIRE(table.addressesIn(toCellAddress("A1"), toCellAddress("B2")) == ab);
    REQUIRE(table.addressesIn(toCellAddress("B2"), toCellAddress("A1")) == ab);
    REQUIRE(table.addressesIn(toCellAddress("A2"), toCellAddress("B1")) == ab);
    REQUIRE(table.addressesIn(toCellAddress("A1"), toCellAddress("A1")) == std::vector<CellAddress>{toCellAddress("A1")});
    REQUIRE(table.addressesIn(toCellAddress("D1"), toCellAddress("E2")).empty());
    REQUIRE(table.addressesIn(toCellAddress("A1"), toCellAddress("ZZZZZZZZZZZ9999999999")).size() == 4);
}

// --- Основни сценарии (стойности, формули, вериги, грешки, изтриване) ---

TEST_CASE("table: formula updates when referenced cell changes")
{
    Table table;
    table.set(at("A1"), "5");
    table.set(at("B1"), "=A1+2");
    REQUIRE(table.get(at("B1")).toNumber() == 7);

    table.set(at("A1"), "10");
    REQUIRE(table.get(at("B1")).toNumber() == 12);
}

TEST_CASE("table: formula chain evaluates across cells")
{
    Table table;
    table.set(at("A1"), "5");
    table.set(at("B1"), "=A1+2");
    table.set(at("A1"), "10");
    table.set(at("C1"), "=B1*2");
    REQUIRE(table.get(at("C1")).toNumber() == 24);
}

TEST_CASE("table: division by zero propagates error to dependent cells")
{
    Table table;
    table.set(at("A1"), "=1/0");
    table.set(at("B1"), "=A1+1");
    REQUIRE_THROWS(table.get(at("A1")));
    REQUIRE_THROWS(table.get(at("B1")));
}

TEST_CASE("table: invalid unquoted text fails and keeps cell unchanged")
{
    Table table;
    table.set(at("A1"), "5");
    REQUIRE_THROWS(table.set(at("A1"), "hello"));
    REQUIRE(table.get(at("A1")).type() == ValueType::Number);
    REQUIRE(table.get(at("A1")).toNumber() == 5);
}

TEST_CASE("table: quoted string is stored as text")
{
    Table table;
    table.set(at("A1"), "\"hello\"");
    REQUIRE(table.get(at("A1")).type() == ValueType::Text);
    REQUIRE(table.get(at("A1")).toString() == "hello");
}

TEST_CASE("table: invalid formula fails and keeps cell unchanged")
{
    Table table;
    table.set(at("A1"), "5");
    REQUIRE_THROWS(table.set(at("A1"), "=1+"));
    REQUIRE(table.get(at("A1")).type() == ValueType::Number);
    REQUIRE(table.get(at("A1")).toNumber() == 5);
}

TEST_CASE("table: setting empty text clears the cell")
{
    Table table;
    table.set(at("A1"), "5");
    table.set(at("A1"), "");
    REQUIRE(table.get(at("A1")).isEmpty());
}

// --- Отделни тестове за цикли ---

TEST_CASE("table: self cycle throws")
{
    Table table;
    table.set(at("A1"), "=A1");
    REQUIRE_THROWS(table.get(at("A1")));
}

TEST_CASE("table: mutual cycle throws for both cells")
{
    Table table;
    table.set(at("A1"), "=B1");
    table.set(at("B1"), "=A1");
    REQUIRE_THROWS(table.get(at("A1")));
    REQUIRE_THROWS(table.get(at("B1")));
}

TEST_CASE("table: a long chain of cells")
{
    Table table;
    table.set(at("A1"), "1");
    for (int row = 2; row <= 22756; ++row) {
        table.set(at("A" + std::to_string(row)),"=A" + std::to_string(row - 1) + "+1");
    }
    REQUIRE(table.get(at("A22756")).toNumber() == 22756);
}