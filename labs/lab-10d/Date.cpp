// Date.cpp - Date class implementation
// author Dhruv

#include "Date.h"

// Default constructor
Date::Date() : day(1), month(1), year(2000)
{
}

// Parameterised constructor
Date::Date(int day, int month, int year)
    : day(day), month(month), year(year)
{
}

int Date::GetDay() const
{
    return day;
}

int Date::GetMonth() const
{
    return month;
}

int Date::GetYear() const
{
    return year;
}

void Date::SetDay(int day)
{
    this->day = day;
}

void Date::SetMonth(int month)
{
    this->month = month;
}

void Date::SetYear(int year)
{
    this->year = year;
}

// Compare year first, then month, then day
bool Date::operator<(const Date& other) const
{
    if (year != other.year)
        return year < other.year;
    if (month != other.month)
        return month < other.month;
    return day < other.day;
}

bool Date::operator>(const Date& other) const
{
    if (year != other.year)
        return year > other.year;
    if (month != other.month)
        return month > other.month;
    return day > other.day;
}

bool Date::operator==(const Date& other) const
{
    return day == other.day && month == other.month && year == other.year;
}

// Print as D/M/YYYY
std::ostream& operator<<(std::ostream& os, const Date& date)
{
    os << date.GetDay() << "/" << date.GetMonth() << "/" << date.GetYear();
    return os;
}
