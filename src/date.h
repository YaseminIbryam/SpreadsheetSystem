#pragma once
#include <string>
#include <stdexcept>

bool isLeapYear(const int year);
int daysInMonth(const int year, const int month);
bool isValidMonth(const int month);
bool isValidDay(const int year, const int month, const int day);
bool isValidDateTail(const int year, const std::string &dateTail);
bool isValidDate(const std::string &s);
long long daysFromCivil(const int y,const int m,const int d);
void civilFromDays(long long days, int &y, int &m, int &d);
long long daysFromStr(const std::string &s);
extern const long long minDays;
extern const long long maxDays;