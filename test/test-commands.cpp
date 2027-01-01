#include <catch2/catch_test_macros.hpp>
#include "commands.h"
#include <string>
#include "tempFile.h"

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
}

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

TEST_CASE("commands: blank lines do nothing")
{
    Table table;
    REQUIRE(execute(table, "") == "");
    REQUIRE(execute(table, "   ") == "");
    REQUIRE(execute(table, "\t") == "");
}

TEST_CASE("commands: case and extra spaces do not matter")
{
    Table table;
    REQUIRE(execute(table, "  set   a1   5  ") == "");
    REQUIRE(execute(table, "Print val A1") == "5");
    REQUIRE(execute(table, "PRINT  EXPR   a1") == "5");
}

TEST_CASE("commands: the expression keeps its inner spaces and quotes")
{
    Table table;
    execute(table, "SET A1 =  1 +   2");
    REQUIRE(execute(table, "PRINT EXPR A1") == "=  1 +   2");
    REQUIRE(execute(table, "PRINT VAL A1") == "3");
    execute(table, "SET B1 \"hello  world\"");
    REQUIRE(execute(table, "PRINT EXPR B1") == "\"hello  world\"");
}

TEST_CASE("commands: SET then PRINT")
{
    Table table;
    REQUIRE(execute(table, "SET A1 5") == "");
    REQUIRE(execute(table, "SET B1 =A1+2") == "");
    REQUIRE(execute(table, "PRINT VAL B1") == "7");
    REQUIRE(execute(table, "PRINT EXPR B1") == "=A1+2");
    execute(table, "SET A1 10");
    REQUIRE(execute(table, "PRINT VAL B1") == "12");
}

TEST_CASE("commands: an empty cell prints an empty line")
{
    Table table;
    REQUIRE(execute(table, "PRINT VAL C9") == "");
    REQUIRE(execute(table, "PRINT EXPR C9") == "");
}

TEST_CASE("commands: evaluation errors print #ERR and can be fixed")
{
    Table table;
    execute(table, "SET A1 =1/0");
    execute(table, "SET B1 =A1+1");
    REQUIRE(execute(table, "PRINT VAL A1") == "#ERR");
    REQUIRE(execute(table, "PRINT VAL B1") == "#ERR");
    REQUIRE(execute(table, "PRINT EXPR A1") == "=1/0");
    execute(table, "SET A1 4");
    REQUIRE(execute(table, "PRINT VAL B1") == "5");
}

TEST_CASE("commands: cycles print #ERR and do not poison later reads")
{
    Table table;
    execute(table, "SET A1 =B1");
    execute(table, "SET B1 =A1");
    REQUIRE(execute(table, "PRINT VAL A1") == "#ERR");
    REQUIRE(execute(table, "PRINT VAL A1") == "#ERR");
    execute(table, "SET B1 5");
    REQUIRE(execute(table, "PRINT VAL A1") == "5");
    execute(table, "SET C1 =C1");
    REQUIRE(execute(table, "PRINT VAL C1") == "#ERR");
}

TEST_CASE("commands: a bad SET keeps the old cell")
{
    Table table;
    execute(table, "SET A1 5");
    REQUIRE(startsWithError(execute(table, "SET A1 hello")));
    REQUIRE(startsWithError(execute(table, "SET A1 =1+")));
    REQUIRE(startsWithError(execute(table, "SET A1 --5")));
    REQUIRE(execute(table, "PRINT EXPR A1") == "5");
}

TEST_CASE("commands: SET needs a valid reference and an expression")
{
    Table table;
    REQUIRE(startsWithError(execute(table, "SET")));
    REQUIRE(startsWithError(execute(table, "SET A1")));
    REQUIRE(startsWithError(execute(table, "SET A1    ")));
    REQUIRE(startsWithError(execute(table, "SET Z0 5")));
    REQUIRE(startsWithError(execute(table, "SET 1A 5")));
    REQUIRE(startsWithError(execute(table, "SET AAAAAAAAAAAAAA1 5")));
}

TEST_CASE("commands: PRINT with wrong arguments")
{
    Table table;
    REQUIRE(startsWithError(execute(table, "PRINT")));
    REQUIRE(startsWithError(execute(table, "PRINT VAL")));
    REQUIRE(startsWithError(execute(table, "PRINT FOO A1")));
    REQUIRE(startsWithError(execute(table, "PRINT VAL Z0")));
    REQUIRE(startsWithError(execute(table, "PRINT VAL A1 B2")));
}

TEST_CASE("commands: PRINT ALL")
{
    Table table;
    REQUIRE(execute(table, "PRINT VAL ALL") == "");
    execute(table, "SET A1 5");
    execute(table, "SET B1 =A1+2");
    REQUIRE(execute(table, "PRINT VAL ALL") == "  | A | B\n1 | 5 | 7");
    REQUIRE(execute(table, "PRINT EXPR ALL") == "  | A | B\n1 | 5 | =A1+2");
    REQUIRE(execute(table, "print val all") == execute(table, "PRINT VAL ALL"));
}

TEST_CASE("commands: unknown commands and Windows line endings")
{
    Table table;
    REQUIRE(startsWithError(execute(table, "XYZ")));
    REQUIRE(startsWithError(execute(table, "SETA1 5")));
    execute(table, "SET A1 5\r");
    REQUIRE(execute(table, "PRINT VAL A1\r") == "5");
}

TEST_CASE("commands: very large addresses work")
{
    Table table;
    const std::string big = std::string(11, 'Z') + std::string(10, '9');
    execute(table, "SET " + big + " 7");
    REQUIRE(execute(table, "PRINT VAL " + big) == "7");
    REQUIRE(execute(table, "PRINT VAL A1") == "");
}

TEST_CASE("commands: SAVE and LOAD through execute")
{
    TempCsvFile file("cmd_save_load.csv");
    const std::string path = file.path().string();
    Table table;
    execute(table, "SET A1 5");
    execute(table, "SET B1 =A1 + 2");
    REQUIRE(execute(table, "SAVE " + path) == "");
    REQUIRE(file.readRaw() == "5;=A1 + 2\n");

    Table other;
    REQUIRE(execute(other, "LOAD " + path) == "");
    REQUIRE(execute(other, "PRINT VAL B1") == "7");
    REQUIRE(execute(other, "PRINT EXPR B1") == "=A1 + 2");
}

TEST_CASE("commands: paths with spaces, quoted or not")
{
    TempCsvFile file("cmd save with spaces.csv");
    const std::string path = file.path().string();
    Table table;
    execute(table, "SET A1 5");
    REQUIRE(execute(table, "SAVE \"" + path + "\"") == "");
    REQUIRE(file.readRaw() == "5\n");
    Table other;
    REQUIRE(execute(other, "LOAD " + path) == "");
    REQUIRE(execute(other, "PRINT VAL A1") == "5");
}

TEST_CASE("commands: SAVE and LOAD argument errors")
{
    Table table;
    REQUIRE(startsWithError(execute(table, "SAVE")));
    REQUIRE(startsWithError(execute(table, "LOAD")));
    REQUIRE(startsWithError(execute(table, "SAVE \"unclosed.csv")));
    REQUIRE(startsWithError(execute(
        table, "LOAD " + (fs::temp_directory_path() / "missing_12345.csv").string())));
}

TEST_CASE("commands: PRINT without a reference gives a usage message")
{
    Table table;
    REQUIRE(execute(table, "PRINT VAL").find("Usage") != std::string::npos);
    REQUIRE(execute(table, "PRINT").find("Usage") != std::string::npos);
}

TEST_CASE("commands: a huge number is a clear error")
{
    Table table;
    const std::string out = execute(table, "SET A1 " + std::string(400, '9'));
    REQUIRE(out.rfind("Error", 0) == 0);
    REQUIRE(out.find("too large") != std::string::npos);
}