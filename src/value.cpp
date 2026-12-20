#include "value.h"
#include "chars.h"
#include "date.h"
#include <utility>
#include <stdexcept>
#include <sstream> // за toString() на число
#include <iomanip> // за toString() на число
#include <cmath>

Value Value::number(const double n)
{
    Value v;
    v.data = n;
    return v;
}
Value Value::text(std::string s) {
    Value v;
    v.data = std::move(s);
    return v;
}
Value Value::boolean(const bool b) {
    Value v;
    v.data = b;
    return v;
}
Value Value::date(const long long days) {
    Value v;
    v.data = Date{days};
    return v;
}

Value Value::defaultOf(const ValueType t) const
{
    switch (t)
    {
    case ValueType::Number:
        return Value::number(0);
    case ValueType::Text:
        return Value::text("");
    case ValueType::Bool:
        return Value::boolean(false);
    case ValueType::Date:
        return Value::date(0);
    case ValueType::Empty:
        return Value();
    }
    return Value();
}

ValueType Value::type() const {
    if (std::holds_alternative<std::monostate>(data)) {
        return ValueType::Empty;
    }
    if (std::holds_alternative<double>(data)) {
        return ValueType::Number;
    }
    if (std::holds_alternative<std::string>(data)) {
        return ValueType::Text;
    }
    if (std::holds_alternative<Date>(data)) {
        return ValueType::Date;
    }
    return ValueType::Bool;
}
bool Value::isEmpty() const {
    return type() == ValueType::Empty;
}

// TRUE и FALSE се интерпретират съответно като 0 и 1.
//Датите се конвертират до съответния им timestamp.Символните низове се конвертират като се погледнат началните им символи.

double Value::toNumber() const
{
    switch (type())
    {
    case ValueType::Empty:
        return 0;
    case ValueType::Number:
        return std::get<double>(data);
    case ValueType::Bool:
        return std::get<bool>(data) ? 1 : 0;
    case ValueType::Text: 
    { 
        size_t pos = 0;
        bool foundDigits = false;
        const std::string &s = std::get<std::string>(data);
        if (pos < s.size() && (s[pos] == '-' || s[pos] == '+'))
        {
            ++pos;
        }
        
        while (pos < s.size() && isDigit(s[pos]))
        {
            foundDigits = true;
            ++pos;
        }
        if (foundDigits && pos + 1 < s.size() && s[pos] == '.' && isDigit(s[pos+1])) {
            pos += 2;
            while (pos < s.size() && isDigit(s[pos]))
            {
                ++pos;
            }
        }

        return foundDigits ? std::stod(s.substr(0, pos)) : 0;
    }
    case ValueType::Date: // дни умножени по 86400 = 60(секунди) * 60(минути) * 24(часа)
        return std::get<Date>(data).days * 86400;
    }
    throw std::logic_error("unreachable");
}
// взима се представянето на стойността като литерал и се огражда в скоби.
std::string Value::toString() const {
    switch (type())
    {
    case ValueType::Empty:
        return "";
    case ValueType::Number:
    {
        double number = std::get<double>(data);
        // -0.0 == 0.0 е true; 
        // присвояването заменя -0.0 с 0.0, за да не се печата "-0"
        if (number == 0)
            number = 0;
        std::ostringstream out;
        out << std::setprecision(15) << number;
        return out.str();
    }
    case ValueType::Bool:
        return std::get<bool>(data) ? "TRUE" : "FALSE";
    case ValueType::Text:
        return std::get<std::string>(data);
    case ValueType::Date:
    {
        std::ostringstream out;
        int year = 0;
        int month = 0;
        int day = 0;
        civilFromDays(std::get<Date>(data).days, year, month, day);
        out << std::setfill('0')
        << std::setw(4) << year << '-'
        << std::setw(2) << month << '-'
        << std::setw(2) << day;
        return out.str();
    }
    }
    throw std::logic_error("unreachable");
}
// Нулата и празният низ се интерпретират като FALSE, а всички останали стойности като TRUE. значи и 1970-01-01 е TRUE

bool Value::toBool() const {
    switch (type())
    {
    case ValueType::Empty:
        return false;
    case ValueType::Number:
    {
        return std::get<double>(data);
    }
    case ValueType::Bool:
        return std::get<bool>(data);
    case ValueType::Text:
    {
        return !std::get<std::string>(data).empty();
    }
    case ValueType::Date:
        return true;
    }
    throw std::logic_error("unreachable");
}
// Числата се интерпретират като timestamp и той определя датата.
// Ако е даден символен низ и той съдържа представяне на дата, тази дата е съответната оценка (например "2022-10-01"). В противен случай се взима датата 1970-01-01.
// Булевите стойности се интерпретират винаги като 1970-01-01.

Date Value::toDate() const {
    Date date{0};
    switch (type())
    {
    case ValueType::Empty:
    case ValueType::Bool:
        date.days = 0;
        return date;
    case ValueType::Number:
    {
        double days = std::floor(std::get<double>(data)/ 86400.0);
        if (!(days >= minDays && days <= maxDays))
            throw std::runtime_error("date out of range");
        date.days = static_cast<long long>(days);
        return date;
    }
    case ValueType::Text:
    {
        const std::string& s = std::get<std::string>(data);
        if (isValidDate(s)) {
            date.days = daysFromCivil(std::stoi(s.substr(0, 4)), std::stoi(s.substr(5, 2)), std::stoi(s.substr(8, 2)));
        }
        return date;
    }
    case ValueType::Date:
        return std::get<Date>(data);
    }
    throw std::logic_error("unreachable");
}
// ново
int rank(const ValueType t) {
    switch (t)
    {
    case ValueType::Number:
    case ValueType::Date:
        return 0;
    case ValueType::Text:
        return 1;
    case ValueType::Bool:
        return 2;
    }
    throw std::invalid_argument("Not a valid Value type");
}

int Value::compare(const Value &other) const {
    if(type() == other.type()) {
        switch (type())
        {
        case ValueType::Empty:
            return 0;
        case ValueType::Bool: 
        {
            bool left = std::get<bool>(data);
            bool right = std::get<bool>(other.data);

            if (left == right)
                return 0;
            return left ? 1 : -1;
        }
        case ValueType::Number:
        {
            double left = std::get<double>(data);
            double right = std::get<double>(other.data);
            if (left < right)
                return -1;
            if (left > right)
                return 1;
            return 0;
        }
        case ValueType::Text:
        {
            std::string left = upperStr(std::get<std::string>(data));
            std::string right = upperStr(std::get<std::string>(other.data));
            if (left == right)
                return 0;
            return left > right ? 1 : -1;
        }
        case ValueType::Date:
        {
            long long left = std::get<Date>(data).days;
            long long right = std::get<Date>(other.data).days;
            if (left == right)
                return 0;
            return left > right ? 1 : -1;
        }
        }
    }
    if (isEmpty() && !other.isEmpty())
        return defaultOf(other.type()).compare(other);
    if (!isEmpty() && other.isEmpty())
        return compare(defaultOf(type()));
    int leftRank = rank(type());
    int rightRank = rank(other.type());
    if(leftRank == rightRank) {
        return number(toNumber()).compare(number(other.toNumber()));
    }
    return leftRank > rightRank ? 1 : -1;
}