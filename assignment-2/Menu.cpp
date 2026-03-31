// Menu.cpp - Menu class implementation for Assignment 2
// author Dhruv Goswami
// student ID 35373785

#include "Menu.h"
#include "Statistics.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <map>

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::ofstream;
using std::fixed;
using std::setprecision;
using std::map;


// ---------------------------------------------------------------------------
// YearCollector
//
// Collects years from BST InOrder traversal via a static callback.
// Private static storage means these values are NOT accessible as globals
// from outside the class (unlike file-scope globals).
// Pattern derived from testTree.cpp provided with the assignment.
// ---------------------------------------------------------------------------
class YearCollector
{
public:
    static void Add(const int& year)
    {
        m_years.Append(year);
    }

    static void Reset()
    {
        m_years = Vector<int>();
    }

    static const Vector<int>& GetYears()
    {
        return m_years;
    }

private:
    static Vector<int> m_years;
};

Vector<int> YearCollector::m_years;


// ---------------------------------------------------------------------------
// Helper: converts month number to full month name
// ---------------------------------------------------------------------------
static string MonthName(int month)
{
    switch (month)
    {
        case 1:  return "January";
        case 2:  return "February";
        case 3:  return "March";
        case 4:  return "April";
        case 5:  return "May";
        case 6:  return "June";
        case 7:  return "July";
        case 8:  return "August";
        case 9:  return "September";
        case 10: return "October";
        case 11: return "November";
        case 12: return "December";
        default: return "Unknown";
    }
}


// ---------------------------------------------------------------------------
// Menu implementation
// ---------------------------------------------------------------------------

Menu::Menu(const map<int, Vector<WeatherRec>>& data, const BST<int>& yearTree)
    : m_data(data), m_yearTree(yearTree)
{
}


void Menu::Run()
{
    int choice = 0;

    while (choice != 5)
    {
        cout << endl;
        cout << "===== ICT283 Weather Data Menu =====" << endl;
        cout << "1. Average wind speed and stdev for a specific month and year" << endl;
        cout << "2. Average temperature and stdev for each month of a year" << endl;
        cout << "3. sPCC for wind/temp/solar for a specific month across all years" << endl;
        cout << "4. Wind speed, temperature, and solar radiation stats to file (per month of a year)" << endl;
        cout << "5. Exit" << endl;
        cout << "Choice: ";

        cin >> choice;

        switch (choice)
        {
            case 1: Option1(); break;
            case 2: Option2(); break;
            case 3: Option3(); break;
            case 4: Option4(); break;
            case 5: cout << "Goodbye." << endl; break;
            default: cout << "Invalid choice. Enter 1-5." << endl;
        }
    }
}


// ---------------------------------------------------------------------------
// Option 1: Average wind speed and stdev for a specific month and year
// ---------------------------------------------------------------------------
void Menu::Option1() const
{
    int month, year;
    cout << "Enter month (1-12): ";
    cin >> month;
    cout << "Enter year: ";
    cin >> year;

    cout << endl;

    // Use BST to verify year exists before querying the map
    if (!m_yearTree.Search(year))
    {
        cout << MonthName(month) << " " << year << ": No Data" << endl;
        return;
    }

    // Look up records for this year
    map<int, Vector<WeatherRec>>::const_iterator it = m_data.find(year);
    if (it == m_data.end())
    {
        cout << MonthName(month) << " " << year << ": No Data" << endl;
        return;
    }

    const Vector<WeatherRec>& recs = it->second;
    Vector<float> speeds;

    for (int i = 0; i < recs.GetSize(); i++)
    {
        if (recs[i].date.GetMonth() == month)
            speeds.Append(recs[i].speed * 3.6f);  // m/s -> km/h
    }

    if (speeds.GetSize() == 0)
    {
        cout << MonthName(month) << " " << year << ": No Data" << endl;
        return;
    }

    cout << fixed << setprecision(1);
    cout << MonthName(month) << " " << year << ":" << endl;
    cout << "Average speed: " << mean(speeds) << " km/h" << endl;
    cout << "Sample stdev: " << stdev(speeds) << endl;
}


// ---------------------------------------------------------------------------
// Option 2: Average temperature and stdev for each month of a given year
// ---------------------------------------------------------------------------
void Menu::Option2() const
{
    int year;
    cout << "Enter year: ";
    cin >> year;

    cout << endl;

    // Use BST to verify year exists before querying the map
    if (!m_yearTree.Search(year))
    {
        cout << year << ": No Data" << endl;
        return;
    }

    map<int, Vector<WeatherRec>>::const_iterator it = m_data.find(year);
    if (it == m_data.end())
    {
        cout << year << ": No Data" << endl;
        return;
    }

    const Vector<WeatherRec>& recs = it->second;
    cout << fixed << setprecision(1);
    cout << year << endl;

    for (int m = 1; m <= 12; m++)
    {
        Vector<float> temps;

        for (int i = 0; i < recs.GetSize(); i++)
        {
            if (recs[i].date.GetMonth() == m)
                temps.Append(recs[i].temperature);
        }

        if (temps.GetSize() == 0)
        {
            cout << MonthName(m) << ": No Data" << endl;
        }
        else
        {
            cout << MonthName(m)
                 << ": average: " << mean(temps) << " degrees C"
                 << ", stdev: " << stdev(temps) << endl;
        }
    }
}


// ---------------------------------------------------------------------------
// Option 3: sPCC between wind/temp, wind/solar, temp/solar for a month
//
// Uses BST InOrder traversal with function pointer to collect sorted years.
// For each year, all records matching the given month are collected into
// three parallel Vectors (wind speed, temperature, solar radiation).
// sPCC is computed for each pair.
// ---------------------------------------------------------------------------
void Menu::Option3() const
{
    int month;
    cout << "Enter month (1-12): ";
    cin >> month;

    cout << endl;

    // Traverse BST in sorted order to collect years into YearCollector
    YearCollector::Reset();
    m_yearTree.InOrder(YearCollector::Add);

    const Vector<int>& years = YearCollector::GetYears();

    // Collect parallel data for the given month across all years
    Vector<float> speeds;
    Vector<float> temps;
    Vector<float> solar;

    for (int i = 0; i < years.GetSize(); i++)
    {
        map<int, Vector<WeatherRec>>::const_iterator it = m_data.find(years[i]);
        if (it == m_data.end())
            continue;

        const Vector<WeatherRec>& recs = it->second;

        for (int j = 0; j < recs.GetSize(); j++)
        {
            if (recs[j].date.GetMonth() == month)
            {
                speeds.Append(recs[j].speed * 3.6f);
                temps.Append(recs[j].temperature);
                solar.Append(recs[j].solarRadiation);
            }
        }
    }

    if (speeds.GetSize() < 2)
    {
        cout << MonthName(month) << ": No Data" << endl;
        return;
    }

    cout << fixed << setprecision(2);
    cout << "Sample Pearson Correlation Coefficient for " << MonthName(month) << endl;
    cout << "S_T: " << sPCC(speeds, temps) << endl;
    cout << "S_R: " << sPCC(speeds, solar) << endl;
    cout << "T_R: " << sPCC(temps, solar) << endl;
}


// ---------------------------------------------------------------------------
// Option 4: Write avg wind (stdev, MAD), avg temp (stdev, MAD), total solar
//           for each month of a given year to WindTempSolar.csv
// ---------------------------------------------------------------------------
void Menu::Option4() const
{
    int year;
    cout << "Enter year: ";
    cin >> year;

    cout << endl;

    // Use BST to verify year exists before querying the map
    if (!m_yearTree.Search(year))
    {
        cout << year << ": No Data" << endl;
        return;
    }

    map<int, Vector<WeatherRec>>::const_iterator it = m_data.find(year);
    if (it == m_data.end())
    {
        cout << year << ": No Data" << endl;
        return;
    }

    const Vector<WeatherRec>& recs = it->second;

    ofstream outfile("WindTempSolar.csv");
    outfile << year << endl;

    bool anyData = false;
    outfile << fixed << setprecision(1);

    for (int m = 1; m <= 12; m++)
    {
        Vector<float> speeds;
        Vector<float> temps;
        Vector<float> solarAll;

        for (int i = 0; i < recs.GetSize(); i++)
        {
            if (recs[i].date.GetMonth() == m)
            {
                speeds.Append(recs[i].speed * 3.6f);
                temps.Append(recs[i].temperature);

                if (recs[i].solarRadiation >= 100.0f)
                    solarAll.Append(recs[i].solarRadiation);
            }
        }

        if (speeds.GetSize() == 0 && temps.GetSize() == 0)
            continue;

        anyData = true;

        // Format: MonthName, wind(stdev, mad),temp(stdev, mad),solar
        outfile << MonthName(m) << ",";

        // Wind speed: mean(stdev, mad)
        if (speeds.GetSize() >= 1)
        {
            outfile << mean(speeds)
                    << "(" << stdev(speeds) << ", " << mad(speeds) << ")";
        }
        outfile << ",";

        // Temperature: mean(stdev, mad)
        if (temps.GetSize() >= 1)
        {
            outfile << mean(temps)
                    << "(" << stdev(temps) << ", " << mad(temps) << ")";
        }
        outfile << ",";

        // Solar radiation: total kWh/m2 (readings >= 100 W/m2, 10-min intervals)
        if (solarAll.GetSize() > 0)
        {
            float totalKwh = sum(solarAll) / 6.0f / 1000.0f;
            outfile << totalKwh;
        }

        outfile << endl;
    }

    if (!anyData)
        outfile << "No Data" << endl;

    outfile.close();
    cout << "Output written to WindTempSolar.csv" << endl;
}
