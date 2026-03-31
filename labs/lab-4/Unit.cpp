#include "Unit.h"

using namespace std;

Unit::Unit() : credits(0)
{
}

Unit::Unit(const string& unitId, const string& unitName, int credits)
    : unitId(unitId), unitName(unitName), credits(credits)
{
}

const string& Unit::GetUnitId() const
{
    return unitId;
}

const string& Unit::GetUnitName() const
{
    return unitName;
}

int Unit::GetCredits() const
{
    return credits;
}

void Unit::SetUnitId(const string& unitId)
{
    this->unitId = unitId;
}

void Unit::SetUnitName(const string& unitName)
{
    this->unitName = unitName;
}

void Unit::SetCredits(int credits)
{
    this->credits = credits;
}


ostream& operator<<(ostream& os, const Unit& u)
{
    os << "\tUnit ID: " << u.GetUnitId() << '\n'
       << "\tUnit Name: " << u.GetUnitName() << '\n'
       << "\tCredits: " << u.GetCredits() << '\n';

    return os;
}


istream& operator>>(istream& input, Unit& u)
{
    string unitId;
    input >> unitId;
    u.SetUnitId(unitId);

    // skip rest of line after unitId, then read full unit name line
    input.ignore(256, '\n');
    string unitName;
    getline(input, unitName);
    u.SetUnitName(unitName);

    int credits;
    input >> credits;
    u.SetCredits(credits);

    return input;
}
