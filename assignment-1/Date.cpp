// Date.cpp - Date class implementation

#include "Date.h"

Date::Date() : day(1), month(1), year(2000)
{
}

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
