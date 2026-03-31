// Time.cpp - Time class implementation

#include "Time.h"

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
