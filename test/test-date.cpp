#include <catch2/catch_test_macros.hpp>
#include "date.h"
TEST_CASE("date utils: known dates")
{
    REQUIRE(daysFromCivil(1970, 1, 1) == 0);
    REQUIRE(daysFromCivil(2022, 10, 1) == 19266);
    REQUIRE(daysFromCivil(2000, 3, 1) == 11017);
    REQUIRE(daysFromCivil(2024, 2, 29) == 19782);
    REQUIRE(daysFromCivil(1969, 12, 31) == -1);
}