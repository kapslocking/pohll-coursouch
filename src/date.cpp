#include "date.h"
#include "input.h"
#include "types.h"
#include <ctime>
#include <iomanip>
#include <sstream>

Date::Date()
    : day(1),
      month(1),
      year(2000)
{
}

Date::Date(int day, int month, int year)
    : day(day),
      month(month),
      year(year)
{
    if (!isValid())
    {
        throw InputException(19, "Date", "Invalid calendar date");
    }
}

int Date::getDay() const noexcept
{
    return day;
}

int Date::getMonth() const noexcept
{
    return month;
}

int Date::getYear() const noexcept
{
    return year;
}

void Date::set(int d, int m, int y)
{
    Date candidate;
    candidate.day = d;
    candidate.month = m;
    candidate.year = y;
    if (!candidate.isValid())
    {
        throw InputException(19, "Date", "Invalid calendar date");
    }
    day = d;
    month = m;
    year = y;
}

bool Date::isValid() const noexcept
{
    if (year < 1940 || year > 2100 || month < 1 || month > 12 || day < 1)
    {
        return false;
    }
    static const int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1];
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (month == 2 && leap)
    {
        maxDay = 29;
    }
    return day <= maxDay;
}

std::string Date::toString() const
{
    std::ostringstream ss;
    ss << std::setw(2) << std::setfill('0') << day << '.'
       << std::setw(2) << std::setfill('0') << month << '.'
       << std::setw(4) << std::setfill('0') << year;
    return ss.str();
}

Date Date::fromString(const std::string& text)
{
    std::string clean = Input::trim(text);
    if (clean.size() == 10 && clean[2] == '.' && clean[5] == '.')
    {
        int d = Input::parseIntStrict(clean.substr(0, 2), "Day");
        int m = Input::parseIntStrict(clean.substr(3, 2), "Month");
        int y = Input::parseIntStrict(clean.substr(6, 4), "Year");
        return Date(d, m, y);
    }
    if (clean.size() == 10 && clean[4] == '-' && clean[7] == '-')
    {
        int y = Input::parseIntStrict(clean.substr(0, 4), "Year");
        int m = Input::parseIntStrict(clean.substr(5, 2), "Month");
        int d = Input::parseIntStrict(clean.substr(8, 2), "Day");
        return Date(d, m, y);
    }
    std::string msg = "Expected date in dd.mm.yyyy format, got: '" + clean + "'";
    throw InputException(20, "Date", msg.c_str());
}

Date Date::today()
{
    std::time_t now = std::time(nullptr);
    std::tm* lt = std::localtime(&now);
    if (lt == nullptr)
    {
        return Date(1, 1, 2026);
    }
    return Date(lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
}

int Date::toDays() const
{
    int y = year;
    int m = month;
    if (m <= 2)
    {
        y -= 1;
        m += 12;
    }
    return 365 * y + y / 4 - y / 100 + y / 400 + (153 * (m - 3) + 2) / 5 + day - 1;
}

void Date::writeBinary(std::ostream& out) const
{
    binWritePod(out, day);
    binWritePod(out, month);
    binWritePod(out, year);
}

void Date::readBinary(std::istream& in)
{
    int d = 0;
    int m = 0;
    int y = 0;
    binReadPod(in, d);
    binReadPod(in, m);
    binReadPod(in, y);
    set(d, m, y);
}

bool Date::operator==(const Date& other) const noexcept
{
    return day == other.day && month == other.month && year == other.year;
}

bool Date::operator!=(const Date& other) const noexcept
{
    return !(*this == other);
}

bool Date::operator<(const Date& other) const noexcept
{
    if (year != other.year)
    {
        return year < other.year;
    }
    if (month != other.month)
    {
        return month < other.month;
    }
    return day < other.day;
}

bool Date::operator<=(const Date& other) const noexcept
{
    return *this < other || *this == other;
}

bool Date::operator>(const Date& other) const noexcept
{
    return other < *this;
}

bool Date::operator>=(const Date& other) const noexcept
{
    return !(*this < other);
}

std::ostream& operator<<(std::ostream& out, const Date& d)
{
    out << d.toString();
    return out;
}

std::istream& operator>>(std::istream& in, Date& d)
{
    std::string token;
    if (!(in >> token))
    {
        throw InputException(20, "Date", "Failed to read date");
    }
    d = Date::fromString(token);
    return in;
}
