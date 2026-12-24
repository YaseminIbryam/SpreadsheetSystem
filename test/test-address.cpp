#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "address.h"

TEST_CASE("toCellAddress: simple addresses")
{
    CellAddress a = toCellAddress("A1");
    REQUIRE(a.row == 1);
    REQUIRE(a.col == 1);

    CellAddress b = toCellAddress("B2");
    REQUIRE(b.row == 2);
    REQUIRE(b.col == 2);
}

TEST_CASE("toCellAddress: columns with several letters")
{
    REQUIRE(toCellAddress("Z1").col == 26);
    REQUIRE(toCellAddress("AA1").col == 27);
    REQUIRE(toCellAddress("AB1").col == 28);
    REQUIRE(toCellAddress("AZ1").col == 52);
    REQUIRE(toCellAddress("BA1").col == 53);
}

TEST_CASE("toCellAddress: case does not matter")
{
    CellAddress a = toCellAddress("ab12");
    REQUIRE(a.col == 28);
    REQUIRE(a.row == 12);
}

TEST_CASE("toCellAddress: the large address is valid")
{
    CellAddress a = toCellAddress("ZZZZZZZZZZZ9999999999");
    REQUIRE(a.row == 9999999999ULL);
}

TEST_CASE("toCellAddress: invalid addresses throw")
{
    REQUIRE_THROWS_AS(toCellAddress(""), std::invalid_argument);
    REQUIRE_THROWS_AS(toCellAddress("A"), std::invalid_argument);
    REQUIRE_THROWS_AS(toCellAddress("1"), std::invalid_argument);
    REQUIRE_THROWS_AS(toCellAddress("1A"), std::invalid_argument);
    REQUIRE_THROWS_AS(toCellAddress("A0"), std::invalid_argument);
    REQUIRE_THROWS_AS(toCellAddress("A1B"), std::invalid_argument);
    REQUIRE_THROWS_AS(toCellAddress("A-1"), std::invalid_argument);
}

TEST_CASE("parseAddress: too many letters or digits throws")
{
    REQUIRE_THROWS_AS(toCellAddress("AAAAAAAAAAAAAA1"), std::invalid_argument);      // 14 букви
    REQUIRE_THROWS_AS(toCellAddress("A12345678901234567890"), std::invalid_argument); // 20 цифри
}

TEST_CASE("address: ordering is by row first, then by column")
{
    REQUIRE((toCellAddress("A1") < toCellAddress("B1"))); // един ред, по-малка колона
    REQUIRE((toCellAddress("B1") < toCellAddress("A2"))); // по-малкият ред печели
    REQUIRE(!(toCellAddress("A1") < toCellAddress("A1")));
    REQUIRE(!(toCellAddress("A2") < toCellAddress("B1")));
}