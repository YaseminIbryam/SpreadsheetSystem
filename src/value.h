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

public:
    Value() = default; // празна стойност
    static Value number(const double n);
    static Value text(std::string s);
    static Value boolean(const bool b);
    static Value date(const long long days);

    Value defaultOf(const ValueType t) const;
    bool isEmpty() const;
    double toNumber() const;
    std::string toString() const;
    bool toBool() const;
    Date toDate() const;
    int compare(const Value &other) const; // <0, 0, >0 
};