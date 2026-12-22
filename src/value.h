#pragma once
#include <string>
#include <variant>

enum class ValueType
{
    Empty,
    Number,
    Text,
    Bool,
    Date
};

// дни от 1970-01-01
struct Date
{
    long long days; // заради умножението по 86400 за timestamp
};

class Value
{
private:
    std::variant<std::monostate, double, std::string, bool, Date> data;
    ValueType type() const;
    Value defaultOf(const ValueType t) const;
    template <typename T>
    int compVal(const T &a, const T &b) const;
    int rank(const ValueType &t) const;

public : 
    Value() = default; // празна стойност
    static Value number(const double n);
    static Value text(std::string s);
    static Value boolean(const bool b);
    static Value date(const long long days);

    bool isEmpty() const;
    double toNumber() const;
    std::string toString() const;
    bool toBool() const;
    Date toDate() const;
    int compare(const Value &other) const; // <0, 0, >0

};