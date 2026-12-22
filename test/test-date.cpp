#include <catch2/catch_test_macros.hpp>
#include "date.h"

TEST_CASE("date: isValidDate")
{
    CHECK(isValidDate("1970-01-01"));
    CHECK(isValidDate("2000-02-29"));
    CHECK(isValidDate("2024-02-29"));
    CHECK_FALSE(isValidDate(""));
    CHECK_FALSE(isValidDate("2023-02-29"));
    CHECK_FALSE(isValidDate("1900-02-29"));
    CHECK_FALSE(isValidDate("2024-13-01"));
    CHECK_FALSE(isValidDate("2024-04-31"));
    CHECK_FALSE(isValidDate("24-01-01"));
}

TEST_CASE("date: daysFromCivil")
{
    REQUIRE(daysFromCivil(1970, 1, 1) == 0);
    REQUIRE(daysFromCivil(2022, 10, 1) == 19266);
    REQUIRE(daysFromCivil(2000, 3, 1) == 11017);
    REQUIRE(daysFromCivil(2024, 2, 29) == 19782);
    REQUIRE(daysFromCivil(1969, 12, 31) == -1);
}

TEST_CASE("civilFromDays")
{
    int year, month, day;

    civilFromDays(0, year, month, day);
    CHECK(year == 1970);
    CHECK(month == 1);
    CHECK(day == 1);

    civilFromDays(-1, year, month, day);
    CHECK(year == 1969);
    CHECK(month == 12);
    CHECK(day == 31);

    civilFromDays(11017, year, month, day);
    CHECK(year == 2000);
    CHECK(month == 3);
    CHECK(day == 1);
}