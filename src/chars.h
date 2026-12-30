#pragma once
#include <string>
#include <string_view>
#include <vector>
bool isDigit(const char ch);

bool isLetter(const char ch);

char upper(const char ch);
bool isOperator(const char ch);

std::string upperStr(std::string s);

bool isBlank(char c);

std::string_view trimView(std::string_view sv) noexcept;

void rtrim(std::string &line);
std::string join(const std::vector<std::string> &parts, const std::string &separator);

std::string_view nextWord(std::string_view &rest) noexcept;