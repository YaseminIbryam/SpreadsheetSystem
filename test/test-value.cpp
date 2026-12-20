#include <catch2/catch_test_macros.hpp>
#include "value.h"

TEST_CASE("Value: empty converts to defaults")
{
    Value v;
    REQUIRE(v.isEmpty());
    REQUIRE(v.toNumber() == 0);
    REQUIRE(v.toString() == "");
    REQUIRE(v.toBool() == false);
}

TEST_CASE("Value: bool to number and string")
{
    REQUIRE(Value::boolean(true).toNumber() == 1);
    REQUIRE(Value::boolean(false).toNumber() == 0);
    REQUIRE(Value::boolean(true).toString() == "TRUE");
    REQUIRE(Value::boolean(false).toString() == "FALSE");
}

TEST_CASE("Value: number to string")
{
    REQUIRE(Value::number(123).toString() == "123");
    REQUIRE(Value::number(1.5).toString() == "1.5");
    REQUIRE(Value::number(-7).toString() == "-7");
    REQUIRE(Value::number(-0).toString() == "0");
}

TEST_CASE("Value: string to number looks at the leading characters")
{
    REQUIRE(Value::text("-123abcdef").toNumber() == -123);
    REQUIRE(Value::text("12.34 BGN").toNumber() == 12.34);
    REQUIRE(Value::text("$56").toNumber() == 0);
    REQUIRE(Value::text("+5.4").toNumber() == 5.4);
    REQUIRE(Value::text("abc").toNumber() == 0);
    REQUIRE(Value::text("-.9").toNumber() == 0);
    REQUIRE(Value::text("-10.a").toNumber() == -10);
    REQUIRE(Value::text("").toNumber() == 0);
}

TEST_CASE("Value: to bool")
{
    REQUIRE(Value::number(0).toBool() == false);
    REQUIRE(Value::text("").toBool() == false);
    REQUIRE(Value::number(5).toBool() == true);
    REQUIRE(Value::number(-1).toBool() == true);
    REQUIRE(Value::text("x").toBool() == true);
    REQUIRE(Value::boolean(true).toBool() == true);
    
}

TEST_CASE("Value: string to number edge cases")
{
    REQUIRE(Value::text("5").toNumber() == 5);
    REQUIRE(Value::text("7abc").toNumber() == 7);
    REQUIRE(Value::text("+3").toNumber() == 3);
    REQUIRE(Value::text("-").toNumber() == 0);
    REQUIRE(Value::text("-abc").toNumber() == 0);
    REQUIRE(Value::text("12.x").toNumber() == 12);
    REQUIRE(Value::text("1.5.3").toNumber() == 1.5);
}


TEST_CASE("Value: date to number and string")
{
    REQUIRE(Value::date(0).toNumber() == 0);
    REQUIRE(Value::date(19266).toNumber() == 1664582400);
    REQUIRE(Value::date(0).toString() == "1970-01-01");
    REQUIRE(Value::date(19266).toString() == "2022-10-01");
    REQUIRE(Value::date(-1).toString() == "1969-12-31");
}

TEST_CASE("Value: to date")
{
    REQUIRE(Value().toDate().days == 0);
    REQUIRE(Value::number(86400).toDate().days == 1);
    REQUIRE(Value::number(86399).toDate().days == 0);
    REQUIRE(Value::number(-1).toDate().days == -1);
    REQUIRE(Value::text("2022-10-01").toDate().days == 19266);
    REQUIRE(Value::text("hello").toDate().days == 0);
    REQUIRE(Value::text("2022-13-01").toDate().days == 0);
    REQUIRE(Value::boolean(true).toDate().days == 0);
}

TEST_CASE("Value: a real timestamp converts to a date")
{
    REQUIRE(Value::number(1664582400).toDate().days == 19266);
    REQUIRE_THROWS_AS(Value::number(1e18).toDate(), std::runtime_error);
    REQUIRE_THROWS_AS(Value::number(-1e18).toDate(), std::runtime_error);
}
TEST_CASE("Value::compare: same types")
{
    REQUIRE(Value::number(1).compare(Value::number(2)) < 0);
    REQUIRE(Value::number(2).compare(Value::number(2)) == 0);
    REQUIRE(Value::text("a").compare(Value::text("b")) < 0);
    REQUIRE(Value::boolean(false).compare(Value::boolean(true)) < 0);
    REQUIRE(Value::date(1).compare(Value::date(0)) > 0);
}

TEST_CASE("Value::compare: different types follow the type order")
{
    REQUIRE(Value::number(999).compare(Value::text("a")) < 0);
    REQUIRE(Value::text("zzz").compare(Value::boolean(false)) < 0);
    REQUIRE(Value::number(5).compare(Value::boolean(false)) < 0);
    REQUIRE(Value::date(1).compare(Value::number(86400)) == 0);
}

TEST_CASE("Value::compare: empty takes the type of the other value")
{
    REQUIRE(Value().compare(Value()) == 0);
    REQUIRE(Value().compare(Value::number(0)) == 0);
    REQUIRE(Value().compare(Value::text("")) == 0);
    REQUIRE(Value().compare(Value::boolean(false)) == 0);
    REQUIRE(Value().compare(Value::number(1)) < 0);
    REQUIRE(Value().compare(Value::text("a")) < 0);
}

TEST_CASE("Value::compare: strings ignore case")
{
    REQUIRE(Value::text("a").compare(Value::text("A")) == 0);
    REQUIRE(Value::text("a").compare(Value::text("B")) < 0);
}