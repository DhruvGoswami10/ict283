// Time.cpp - Time class implementation
// author Dhruv

#include "Time.h"

#include <iomanip>

Time::Time() : hours(0), minutes(0)
{
}

Time::Time(int hours, int minutes)
    : hours(hours), minutes(minutes)
{
}

int Time::GetHours() const
{
    return hours;
}

int Time::GetMinutes() const
{
    return minutes;
}

void Time::SetHours(int hours)
{
    this->hours = hours;
}

void Time::SetMinutes(int minutes)
{
    this->minutes = minutes;
}

std::ostream& operator<<(std::ostream& os, const Time& t)
{
    os << t.GetHours() << ":"
       << std::setw(2) << std::setfill('0') << t.GetMinutes();
    return os;
}
