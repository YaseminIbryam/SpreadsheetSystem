#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include "csvHandler.h"
#include <catch2/matchers/catch_matchers_string.hpp>
#include "address.h"
#include "commands.h"
#include "table.h"
#include "tempFile.h"



namespace
{
    CellAddress at(const std::string &text) { return toCellAddress(text); }

    void save(const Table &table, const fs::path &path)
    {
        std::string text = path.string();
        std::string_view view = text;
        cmdSave(table, view);
    }

    void load(Table &table, const fs::path &path)
    {
        std::string text = path.string();
        std::string_view view = text;
        cmdLoad(table, view);
    }
}

TEST_CASE("csv: save writes the original texts row by row")
{
    TempCsvFile file("csv_save_basic.csv");
    Table table;
    table.set(at("A1"), "5");
    table.set(at("B1"), "=A1 + 2");
    table.set(at("A2"), "\"hi\"");
    save(table, file.path());
    REQUIRE(file.readRaw() == "5;=A1 + 2\n\"hi\";\n");
}

TEST_CASE("csv: gaps become empty fields and empty rows")
{
    TempCsvFile file("csv_save_gaps.csv");
    Table table;
    table.set(at("A1"), "5");
    table.set(at("C1"), "7");
    table.set(at("A3"), "9");
    save(table, file.path());
    REQUIRE(file.readRaw() == "5;;7\n;;\n9;;\n");
}

TEST_CASE("csv: an empty table gives an empty file")
{
    TempCsvFile file("csv_save_empty.csv");
    Table table;
    save(table, file.path());
    REQUIRE(file.readRaw().empty());
}

TEST_CASE("csv: a table that is too large to save is refused")
{
    TempCsvFile file("csv_save_huge.csv");
    Table table;
    table.set(at("A1"), "1");
    table.set(at(std::string(11, 'Z') + std::string(10, '9')), "1");
    REQUIRE_THROWS_AS(save(table, file.path()), std::invalid_argument);
}

TEST_CASE("csv: saving into a missing folder fails")
{
    Table table;
    table.set(at("A1"), "1");
    REQUIRE_THROWS_AS(save(table, fs::temp_directory_path() / "no_such_dir_12345" / "x.csv"),std::runtime_error);
}

TEST_CASE("csv: load puts each field in its cell")
{
    TempCsvFile file("csv_load_basic.csv");
    file.writeRaw("5;=A1+2\n\"hi\";\n");
    Table table;
    load(table, file.path());
    REQUIRE(table.textOf(at("A1")) == "5");
    REQUIRE(table.textOf(at("B1")) == "=A1+2");
    REQUIRE(table.textOf(at("A2")) == "\"hi\"");
    REQUIRE(table.size() == 3);
}

TEST_CASE("csv: the example line from the task loads")
{
    TempCsvFile file("csv_load_example.csv");
    file.writeRaw("123.456; \"one;two;three;four\"; 2022-10-01\n");
    Table table;
    load(table, file.path());
    REQUIRE(table.get(at("A1")).toNumber() == 123.456);
    REQUIRE(table.get(at("B1")).toString() == "one;two;three;four");
    REQUIRE(table.get(at("C1")).type() == ValueType::Date);
}

TEST_CASE("csv: Windows line endings are removed")
{
    TempCsvFile file("csv_load_crlf.csv");
    file.writeRaw("5;6\r\n");
    Table table;
    load(table, file.path());
    REQUIRE(table.textOf(at("B1")) == "6");
}

TEST_CASE("csv: forward references and cycles load, the cycle fails on evaluation")
{
    TempCsvFile file("csv_load_refs.csv");
    file.writeRaw("=A2\n5\n");
    Table table;
    load(table, file.path());
    REQUIRE(table.get(at("A1")).toNumber() == 5);

    file.writeRaw("=B1;=A1\n");
    load(table, file.path());
    REQUIRE_THROWS_AS(table.get(at("A1")), std::runtime_error);
}

TEST_CASE("csv: load replaces the old contents")
{
    TempCsvFile file("csv_load_replace.csv");
    file.writeRaw("5\n");
    Table table;
    table.set(at("A1"), "1");
    table.set(at("Z9"), "2");
    load(table, file.path());
    REQUIRE(table.size() == 1);
    REQUIRE(table.textOf(at("A1")) == "5");
}

TEST_CASE("csv: a bad field reports its position and keeps the old table")
{
    TempCsvFile file("csv_load_bad.csv");
    file.writeRaw("5;hello\n");
    Table table;
    table.set(at("A1"), "1");
    using Catch::Matchers::ContainsSubstring;
    REQUIRE_THROWS_WITH(load(table, file.path()), ContainsSubstring("line 1") && ContainsSubstring("column B"));
    REQUIRE(table.size() == 1);
    REQUIRE(table.textOf(at("A1")) == "1");
}

TEST_CASE("csv: a missing file keeps the old table")
{
    Table table;
    table.set(at("A1"), "1");
    REQUIRE_THROWS_AS(load(table, fs::temp_directory_path() / "missing_12345.csv"),std::runtime_error);
    REQUIRE(table.textOf(at("A1")) == "1");
}

TEST_CASE("csv: save then load gives the same table")
{
    TempCsvFile file("csv_roundtrip.csv");
    Table table;
    table.set(at("A1"), "123.456");
    table.set(at("B1"), "\"one;two\"");
    table.set(at("C1"), "2022-10-01");
    table.set(at("A2"), "=IF(A1 > 100; \"big\"; \"small\")");
    table.set(at("B2"), "=A1 + 2");
    table.set(at("C3"), "TRUE");
    save(table, file.path());

    Table loaded;
    load(loaded, file.path());
    REQUIRE(formatTable(loaded, false) == formatTable(table, false));
    REQUIRE(formatTable(loaded, true) == formatTable(table, true));
}