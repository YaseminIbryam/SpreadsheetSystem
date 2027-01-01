#include "date.h"
#include "textHelpers.h"
const long long minDays = daysFromCivil(1, 1, 1);
const long long maxDays = daysFromCivil(9999, 12, 31);
bool isLeapYear(const int year)
{
    if (year % 400 == 0)
    {
        return true;
    }
    else if (year % 100 == 0)
    {
        return false;
    }
    else if (year % 4 == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

int daysInMonth(const int year, const int month)
{
    if (month == 2)
    {
        return isLeapYear(year) ? 29 : 28;
    }
    if (month <= 7)
    {
        return month % 2 == 0 ? 30 : 31;
    }
    else
    {
        return month % 2 == 0 ? 31 : 30;
    }
}
bool isValidMonth(const int month)
{
    return 1 <= month && month <= 12;
}
bool isValidDay(const int year, const int month, const int day)
{
    return daysInMonth(year, month) >= day && day >= 1;
}

bool isValidDateTail(const int year, const std::string &dateTail)
{
    std::size_t size = 6;
    for (std::size_t i = 0; i < size; ++i)
    {
        if (i % 3 == 0) // 0 или 3
        {
            if (dateTail[i] != '-')
                return false;
        }
        else
        {
            if (!isDigit(dateTail[i]))
                return false;
        }
    }
    int month = std::stoi(dateTail.substr(1, 2));
    int day = std::stoi(dateTail.substr(4, 2));
    if (!isValidMonth(month) || !isValidDay(year, month, day))
    {
        return false;
    }
    return true;
}

bool isValidDate(const std::string &s)
{
    if (s.size() != 10)
        return false;
    for (std::size_t i = 0; i < 4; ++i)
    {
        if (!isDigit(s[i]))
            return false;
    }
    return isValidDateTail(std::stoi(s.substr(0, 4)), s.substr(4));
}

long long daysFromCivil(const int y, const int m, const int d)
{
    long long days = 0;
    for (int year = 1970; year < y; ++year)
        days += isLeapYear(year) ? 366 : 365;
    for (int year = y; year < 1970; ++year)
        days -= isLeapYear(year) ? 366 : 365;
    for (int month = 1; month < m; ++month)
        days += daysInMonth(y, month);
    return days + (d - 1);
}

long long daysFromStr(const std::string &s) {

    return daysFromCivil(std::stoi(s.substr(0, 4)), std::stoi(s.substr(5, 2)), std::stoi(s.substr(8, 2)));
    ;
}

void civilFromDays(long long days, int &y, int &m, int &d)
{
    y = 1970;
    while (days < 0)
    {
        --y;
        days += isLeapYear(y) ? 366 : 365;
    }
    while (days >= (isLeapYear(y) ? 366 : 365))
    {
        days -= isLeapYear(y) ? 366 : 365;
        ++y;
    }
    m = 1;
    while (days >= daysInMonth(y, m))
    {
        days -= daysInMonth(y, m);
        ++m;
    }
    d = static_cast<int>(days) + 1;
}
