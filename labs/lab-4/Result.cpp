#include "Result.h"

using namespace std;

Result::Result() : marks(0)
{
}

Result::Result(const Unit& unit, int marks, const Date& date)
    : unit(unit), marks(marks), date(date)
{
}

const Unit& Result::GetUnit() const
{
    return unit;
}

int Result::GetMarks() const
{
    return marks;
}

const Date& Result::GetDate() const
{
    return date;
}

int Result::GetCredits() const
{
    return unit.GetCredits();
}

void Result::SetUnit(const Unit& unit)
{
    this->unit = unit;
}

void Result::SetMarks(int marks)
{
    this->marks = marks;
}

void Result::SetDate(const Date& date)
{
    this->date = date;
}


ostream& operator<<(ostream& os, const Result& r)
{
    const string monthNames[] = {
        "", "January", "February", "March", "April",
        "May", "June", "July", "August", "September",
        "October", "November", "December"
    };

    os << r.GetUnit();

    os << "\tMarks: " << r.GetMarks() << '\n'
       << "Date: " << r.GetDate().GetDay() << " "
       << monthNames[r.GetDate().GetMonth()] << " "
       << r.GetDate().GetYear() << '\n';

    return os;
}


istream& operator>>(istream& input, Result& r)
{
    Unit u;
    input >> u;
    r.SetUnit(u);

    int marks;
    input >> marks;
    r.SetMarks(marks);

    int day, month, year;
    input >> day >> month >> year;
    r.SetDate(Date(day, month, year));

    return input;
}
