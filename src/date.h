#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <string>

class Date
{
private:
    int day;
    int month;
    int year;

public:
    Date();
    Date(int day, int month, int year);

    int getDay() const noexcept;
    int getMonth() const noexcept;
    int getYear() const noexcept;
    void set(int day, int month, int year);

    bool isValid() const noexcept;
    std::string toString() const;
    static Date fromString(const std::string& text);
    static Date today();
    int toDays() const;

    void writeBinary(std::ostream& out) const;
    void readBinary(std::istream& in);

    bool operator==(const Date& other) const noexcept;
    bool operator!=(const Date& other) const noexcept;
    bool operator<(const Date& other) const noexcept;
    bool operator<=(const Date& other) const noexcept;
    bool operator>(const Date& other) const noexcept;
    bool operator>=(const Date& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const Date& d);
    friend std::istream& operator>>(std::istream& in, Date& d);
};

#endif
