#include <catch2/catch_test_macros.hpp>
#include "calculator.h"
#include "table.h"


TEST_CASE("calculate: a single number")
{
    Table table;
    REQUIRE(calculate("5", table).toNumber() == 5);
}

TEST_CASE("calculate: sum of products")
{
    Table table;
    REQUIRE(calculate("2*3+4", table).toNumber() == 10);
    REQUIRE(calculate("2*3+4*5", table).toNumber() == 26);
    REQUIRE(calculate("1+2+3", table).toNumber() == 6);
}

TEST_CASE("calculate: precedence and parentheses")
{
    Table table;
    REQUIRE(calculate("1+2*3", table).toNumber() == 7);
    REQUIRE(calculate("(1+2)*3", table).toNumber() == 9);
}

TEST_CASE("calculate: power")
{
    Table table;
    REQUIRE(calculate("2^3", table).toNumber() == 8);
    REQUIRE(calculate("4^0.5", table).toNumber() == 2);
}

TEST_CASE("calculate: left associativity")
{
    Table table;
    REQUIRE(calculate("10-4-3", table).toNumber() == 3);
    REQUIRE(calculate("8/2/2", table).toNumber() == 2);
    REQUIRE(calculate("2^3^2", table).toNumber() == 64);
}
TEST_CASE("calculate: unary operators")
{
    Table table;
    REQUIRE(calculate("-5", table).toNumber() == -5);
    REQUIRE(calculate("+5", table).toNumber() == 5);
    REQUIRE(calculate("2*-3", table).toNumber() == -6);
    REQUIRE(calculate("-2^2", table).toNumber() == 4);
    REQUIRE(calculate("--5", table).toNumber() == 5);
    REQUIRE(calculate("-+-+5", table).toNumber() == 5);
}

TEST_CASE("calculate: malformed input throws")
{
    Table table;
    REQUIRE_THROWS_AS(calculate("1+", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("(1+2", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("1 2", table), std::invalid_argument);
}

TEST_CASE("calculate: division by zero throws")
{
    Table table;
    REQUIRE_THROWS_AS(calculate("1/0", table), std::runtime_error);
}

TEST_CASE("calculate: invalid power throws")
{
    Table table;
    REQUIRE_THROWS_AS(calculate("(-8)^0.5", table), std::runtime_error);
}

TEST_CASE("calculate: comparison operators")
{
    Table table;
    REQUIRE(calculate("1<2", table).toBool() == true);
    REQUIRE(calculate("2<1", table).toBool() == false);
    REQUIRE(calculate("2>1", table).toBool() == true);
    REQUIRE(calculate("2=2", table).toBool() == true);
    REQUIRE(calculate("2!=2", table).toBool() == false);
    REQUIRE(calculate("1+1=2", table).toBool() == true);
}

TEST_CASE("calculate: literals of every type")
{
    Table table;
    REQUIRE(calculate("\"hello\"", table).toString() == "hello");
    REQUIRE(calculate("TRUE", table).toBool() == true);
    REQUIRE(calculate("false", table).toBool() == false);
    REQUIRE(calculate("2022-10-01", table).toDate().days == 19266);
}

TEST_CASE("calculate: comparing different types")
{
    Table table;
    REQUIRE(calculate("\"a\" = \"A\"", table).toBool() == true);
    REQUIRE(calculate("5 < \"a\"", table).toBool() == true);
    REQUIRE(calculate("\"a\" < TRUE", table).toBool() == true);
}

TEST_CASE("calculate: arithmetic converts types")
{
    Table table;
    REQUIRE(calculate("TRUE + 1", table).toNumber() == 2);
    REQUIRE(calculate("\"5\" + 1", table).toNumber() == 6);
    REQUIRE(calculate("\"abc\" + 1", table).toNumber() == 1);
    REQUIRE(calculate("\"123abc\" * 3", table).toNumber() == 369);
}

TEST_CASE("calculate: IF function")
{
    Table table;
    REQUIRE(calculate("IF(TRUE; 1; 2)", table).toNumber() == 1);
    REQUIRE(calculate("IF(FALSE; 1; 2)", table).toNumber() == 2);
    REQUIRE(calculate("IF(1; 1/1; 1/0)", table).toNumber() == 1);
    REQUIRE(calculate("IF(0; 1/0; 5)", table).toNumber() == 5);
}

TEST_CASE("calculate: AND and OR functions")
{
    Table table;
    REQUIRE(calculate("AND(TRUE; TRUE)", table).toBool() == true);
    REQUIRE(calculate("AND(TRUE; FALSE)", table).toBool() == false);
    REQUIRE(calculate("OR(FALSE; TRUE)", table).toBool() == true);
    REQUIRE(calculate("AND(TRUE; 1; \"x\")", table).toBool() == true);
    REQUIRE(calculate("AND(TRUE)", table).toBool() == true);
    REQUIRE(calculate("OR(0)", table).toBool() == false);
    REQUIRE_THROWS_AS(calculate("AND(FALSE; 1/0)", table), std::runtime_error);
}

TEST_CASE("calculate: NOT function")
{
    Table table;
    REQUIRE(calculate("NOT(0)", table).toBool() == true);
    REQUIRE(calculate("NOT(TRUE)", table).toBool() == false);
}

TEST_CASE("calculate: CONCATENATE function")
{
    Table table;
    REQUIRE(calculate("CONCATENATE(\"a\"; \"b\")", table).toString() == "ab");
    REQUIRE(calculate("CONCATENATE(\"a\"; 1)", table).toString() == "a1");
}

TEST_CASE("calculate: function errors")
{
    Table table;
    REQUIRE_THROWS_AS(calculate("IF(1; 2)", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("NOT()", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("FOO(1)", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("IF(1; 2; 3", table), std::exception);
}

TEST_CASE("calculate: function edge cases and nesting")
{
    Table table;

    // Вложени функции и изрази вътре в аргументи
    REQUIRE(calculate("IF(1 < 2; CONCATENATE(\"ok:\"; 1 + 2); 1/0)", table).toString() == "ok:3");
    REQUIRE(calculate("IF(NOT(0); AND(TRUE; 1); OR(FALSE; 0))", table).toBool() == true);
    REQUIRE(calculate("NOT(AND(TRUE; FALSE))", table).toBool() == true);

    // Гранични случаи за AND / OR (1 аргумент и пълно оценяване при OR)
    REQUIRE(calculate("AND(0)", table).toBool() == false);
    REQUIRE(calculate("OR(TRUE)", table).toBool() == true);
    REQUIRE_THROWS_AS(calculate("OR(TRUE; 1/0)", table), std::runtime_error);

    // CONCATENATE с булеви стойности и празен низ
    REQUIRE(calculate("CONCATENATE(\"\"; TRUE)", table).toString().size() > 0);
    REQUIRE(calculate("CONCATENATE(\"a\"; \"\")", table).toString() == "a");

    // Грешен брой аргументи за останалите функции
    REQUIRE_THROWS_AS(calculate("AND()", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("OR()", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("NOT(1; 0)", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("CONCATENATE(\"a\")", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("CONCATENATE(\"a\"; \"b\"; \"c\")", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("IF(1; 2; 3; 4)", table), std::invalid_argument);

    // Синтаксисни грешки при скоби и разделители
    REQUIRE_THROWS_AS(calculate("IF(1, 2, 3)", table), std::exception);
    REQUIRE_THROWS_AS(calculate("IF(1; ; 3)", table), std::exception);
    REQUIRE_THROWS_AS(calculate("FOO()", table), std::invalid_argument);
}

TEST_CASE("calculate: references read the table")
{
    Table table;
    table.setValue(toCellAddress("A1"), Value::number(5));
    REQUIRE(calculate("A1+2", table).toNumber() == 7);
    REQUIRE(calculate("a1+2", table).toNumber() == 7);
    REQUIRE(calculate("A1+A1", table).toNumber() == 10);
}

TEST_CASE("calculate: an empty cell is 0, empty text and FALSE")
{
    Table table;
    REQUIRE(calculate("B1+2", table).toNumber() == 2);
    REQUIRE(calculate("B1", table).isEmpty());
    REQUIRE(calculate("B1=0", table).toBool() == true);
    REQUIRE(calculate("B1=\"\"", table).toBool() == true);
}

TEST_CASE("calculate: a reference compares with text ignoring case")
{
    Table table;
    table.setValue(toCellAddress("A1"), Value::text("hi"));
    REQUIRE(calculate("A1=\"HI\"", table).toBool() == true);
}

TEST_CASE("calculate: invalid addresses are errors")
{
    Table table;
    REQUIRE_THROWS_AS(calculate("A0+1", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("AAAAAAAAAAAAAA1+1", table), std::invalid_argument);
}

TEST_CASE("calculate: SUM and COUNT over cell ranges")
{
    Table table;
    table.setValue(toCellAddress("A1"), Value::number(1));
    table.setValue(toCellAddress("A2"), Value::number(2));
    table.setValue(toCellAddress("B1"), Value::number(3));
    table.setValue(toCellAddress("C3"), Value::number(9));

    REQUIRE(calculate("SUM(A1; B2)", table).toNumber() == 6);
    REQUIRE(calculate("SUM(B2; A1)", table).toNumber() == 6);
    REQUIRE(calculate("SUM(A2; B1)", table).toNumber() == 6);
    REQUIRE(calculate("COUNT(A1; B2)", table).toNumber() == 3);
    REQUIRE(calculate("SUM(A1; A1)", table).toNumber() == 1);
    REQUIRE(calculate("SUM(D1; E2)", table).toNumber() == 0);
    REQUIRE(calculate("COUNT(D1; E2)", table).toNumber() == 0);
    REQUIRE(calculate("SUM(A1; ZZZZZZZZZZZ9999999999)", table).toNumber() == 15);
}

TEST_CASE("calculate: SUM argument errors")
{
    Table table;
    table.setValue(toCellAddress("A1"), Value::number(1));
    table.setValue(toCellAddress("A2"), Value::number(2));
    table.setValue(toCellAddress("B1"), Value::number(3));
    table.setValue(toCellAddress("C3"), Value::number(9));

    REQUIRE_THROWS_AS(calculate("SUM(1; 2)", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("SUM(A1)", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("SUM(A1; B2; C3)", table), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("SUM(A1; 5)", table), std::invalid_argument);
}