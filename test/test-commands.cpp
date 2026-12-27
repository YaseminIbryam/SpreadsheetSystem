#include <catch2/catch_test_macros.hpp>
#include "commands.h"
#include <string>

namespace
{
    bool startsWithError(const std::string &s)
    {
        return s.rfind("Error", 0) == 0;
    }

    std::string runCmd(Table &table, std::string cmd)
    {
        return execute(table, cmd);
    }
} // namespace

TEST_CASE("Commands::execute: SET and PRINT VAL basic flow")
{
    Table table;
    REQUIRE(runCmd(table, "SET A1 5") == "");
    REQUIRE(runCmd(table, "PRINT VAL A1") == "5");
}

TEST_CASE("Commands::execute: formula evaluation, PRINT EXPR, and recalculation")
{
    Table table;

    REQUIRE(runCmd(table, "SET A1 5") == "");
    REQUIRE(runCmd(table, "SET B1 =A1+2") == "");
    REQUIRE(runCmd(table, "PRINT VAL B1") == "7");
    REQUIRE(runCmd(table, "PRINT EXPR B1") == "=A1+2");

    REQUIRE(runCmd(table, "SET A1 10") == "");
    REQUIRE(runCmd(table, "PRINT VAL B1") == "12");
}

TEST_CASE("Commands::execute: empty cell prints empty string")
{
    Table table;

    REQUIRE(runCmd(table, "PRINT VAL C9") == "");
}

TEST_CASE("Commands::execute: division by zero and circular reference produce #ERR")
{
    Table table;

    REQUIRE(runCmd(table, "SET A1 =1/0") == "");
    REQUIRE(runCmd(table, "PRINT VAL A1") == "#ERR");

    REQUIRE(runCmd(table, "SET C1 =C1") == "");
    REQUIRE(runCmd(table, "PRINT VAL C1") == "#ERR");
}

TEST_CASE("Commands::execute: invalid expressions return Error without mutating cell")
{
    Table table;

    REQUIRE(runCmd(table, "SET A1 5") == "");
    REQUIRE(startsWithError(runCmd(table, "SET A1 hello")));
    REQUIRE(runCmd(table, "PRINT VAL A1") == "5");

    REQUIRE(startsWithError(runCmd(table, "SET A1 +")));
    REQUIRE(runCmd(table, "PRINT VAL A1") == "5");

    REQUIRE(startsWithError(runCmd(table, "SET A1")));
    REQUIRE(runCmd(table, "PRINT VAL A1") == "5");
}

TEST_CASE("Commands::execute: invalid address and unknown command")
{
    Table table;

    REQUIRE(startsWithError(runCmd(table, "PRINT VAL Z0")));
    REQUIRE(runCmd(table, "XYZ") == "Error: XYZ is not a valid command!");
}

TEST_CASE("Commands::execute: case-insensitive command and address")
{
    Table table;

    REQUIRE(runCmd(table, "set a1 5") == "");
    REQUIRE(runCmd(table, "PRINT VAL A1") == "5");
}

TEST_CASE("Commands::execute: quoted string with spaces")
{
    Table table;

    REQUIRE(runCmd(table, "SET A1 \"hello world\"") == "");
    const std::string val = runCmd(table, "PRINT VAL A1");
    REQUIRE((val == "hello world" || val == "\"hello world\""));
}
TEST_CASE("Commands::formatTable: an empty table prints nothing")
{
    Table table;
    REQUIRE(formatTable(table, true) == "");
    REQUIRE(formatTable(table, false) == "");
}

TEST_CASE("Commands::formatTable: values and expressions of three cells")
{
    Table table;
    table.set(toCellAddress("A1"), "5");
    table.set(toCellAddress("B1"), "=A1+2");
    table.set(toCellAddress("C3"), "\"hi\"");
    REQUIRE(formatTable(table, true) ==
            "  | A | B | C\n"
            "1 | 5 | 7 |\n"
            "3 |   |   | hi");
    REQUIRE(formatTable(table, false) ==
            "  | A | B     | C\n"
            "1 | 5 | =A1+2 |\n"
            "3 |   |       | \"hi\"");
}

TEST_CASE("Commands::formatTable: a failing cell shows #ERR")
{
    Table table;
    table.set(toCellAddress("A1"), "=1/0");
    table.set(toCellAddress("B1"), "5");
    REQUIRE(formatTable(table, true) ==
            "  | A    | B\n"
            "1 | #ERR | 5");
}

TEST_CASE("Commands::formatTable: wide tables split into sub-tables")
{
    Table table;
    table.set(toCellAddress("A1"), "11");
    table.set(toCellAddress("B1"), "22");
    table.set(toCellAddress("C1"), "33");
    table.set(toCellAddress("D1"), "44");
    table.set(toCellAddress("A2"), "\"a\"");
    REQUIRE(formatTable(table, true, 14) ==
            "  | A  | B\n"
            "1 | 11 | 22\n"
            "2 | a  |\n"
            "\n"
            "  | C  | D\n"
            "1 | 33 | 44\n"
            "2 |    |");
}

TEST_CASE("Commands::formatTable: a column wider than the screen stands alone")
{
    Table table;
    table.set(toCellAddress("A1"), "1234567890");
    REQUIRE(formatTable(table, true, 8) ==
            "  | A\n"
            "1 | 1234567890");
}

TEST_CASE("Commands::formatTable: a huge address does not print the empty grid")
{
    Table table;
    table.set(toCellAddress(std::string(11, 'Z') + std::string(10, '9')), "1");
    REQUIRE(formatTable(table, true) ==
            std::string(11, ' ') + "| " + std::string(11, 'Z') + "\n" +
                "9999999999 | 1");
}

TEST_CASE("Commands::formatTable a column that exactly fits stays in the same sub-table")
{
    Table table;
    for (const char *a : {"A1", "B1", "C1", "D1", "E1"})
        table.set(toCellAddress(a), "7");
    // етикет 1 + 4 колони по (3 + 1) = 17
    REQUIRE(formatTable(table, true, 17) ==
            "  | A | B | C | D\n"
            "1 | 7 | 7 | 7 | 7\n"
            "\n"
            "  | E\n"
            "1 | 7");
}