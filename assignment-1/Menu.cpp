// Menu.cpp - Menu display and option handlers implementation
// author Dhruv

#include "Menu.h"
#include "Statistics.h"

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;


//Converts month number (1-12) to full month name
string monthToString(int month)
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


void displayMenu()
{
    cout << endl;
    cout << "Menu:" << endl;
    cout << "1. Average wind speed and standard deviation for a specified month and year" << endl;
    cout << "2. Average ambient air temperature and standard deviation for each month of a specified year" << endl;
    cout << "3. Total solar radiation in kWh/m2 for each month of a specified year" << endl;
    cout << "4. Average wind speed, temperature, and solar radiation for each month of a specified year (output to file)" << endl;
    cout << "5. Exit" << endl;
    cout << "Choice: ";
}


// Option 1: Wind speed for a specific month/year
void option1(const Vector<WeatherRec>& data)
{
    int month, year;
    cout << "Enter month (1-12): ";
    cin >> month;
    cout << "Enter year: ";
    cin >> year;

    // collect wind speeds in km/h for matching records
    Vector<float> speeds;
    for (int i = 0; i < data.GetSize(); i++)
    {
        if (data[i].date.GetMonth() == month &&
            data[i].date.GetYear() == year)
        {
            speeds.Append(data[i].speed * 3.6f);
        }
    }

    cout << endl;
    if (speeds.GetSize() == 0)
    {
        cout << monthToString(month) << " " << year
             << ": No Data" << endl;
    }
    else
    {
        cout << fixed << setprecision(1);
        cout << monthToString(month) << " " << year << ":" << endl;
        cout << "Average wind speed: " << mean(speeds) << " km/h" << endl;
        cout << "Average wind speed stdev: " << stdev(speeds) << " km/h" << endl;
    }
}


// 2: Temperature for each month of a year
void option2(const Vector<WeatherRec>& data)
{
    int year;
    cout << "Enter year: ";
    cin >> year;

    cout << endl;
    cout << fixed << setprecision(1);
    cout << year << endl;

    for (int m = 1; m <= 12; m++)
    {
        Vector<float> temps;
        for (int i = 0; i < data.GetSize(); i++)
        {
            if (data[i].date.GetMonth() == m &&
                data[i].date.GetYear() == year)
            {
                temps.Append(data[i].temperature);
            }
        }

        if (temps.GetSize() == 0)
        {
            cout << monthToString(m) << ": No Data" << endl;
        }
        else
        {
            cout << monthToString(m)
                 << ": average: " << mean(temps) << " degrees C"
                 << ", stdev: " << stdev(temps) << endl;
        }
    }
}


//option 3: Solar radiation for each month of a year
void option3(const Vector<WeatherRec>& data)
{
    int year;
    cout << "Enter year: ";
    cin >> year;

    cout << endl;
    cout << fixed << setprecision(1);
    cout << year << endl;

    for (int m = 1; m <= 12; m++)
    {
        //only use readings >= 100 W/m^2
        Vector<float> solar;
        for (int i = 0; i < data.GetSize(); i++)
        {
            if (data[i].date.GetMonth() == m &&
                data[i].date.GetYear() == year &&
                data[i].solarRadiation >= 100)
            {
                solar.Append(data[i].solarRadiation);
            }
        }

        if (solar.GetSize() == 0)
        {
            cout << monthToString(m) << ": No Data" << endl;
        }
        else
        {
            // convert 10-min W/m^2 readings to kWh/m^2
            float totalKwh = sum(solar) / 6.0f / 1000.0f;
            cout << monthToString(m)
                 << ": " << totalKwh << " kWh/m2" << endl;
        }
    }
}


//option 4: All stats to CSV file
void option4(const Vector<WeatherRec>& data)
{
    int year;
    cout << "Enter year: ";
    cin >> year;

    ofstream outfile("WindTempSolar.csv");
    outfile << year << endl;

    bool anyData = false;
    outfile << fixed << setprecision(1);

    for (int m = 1; m <= 12; m++)
    {
        Vector<float> speeds;
        Vector<float> temps;
        Vector<float> solar;

        for (int i = 0; i < data.GetSize(); i++)
        {
            if (data[i].date.GetMonth() == m &&
                data[i].date.GetYear() == year)
            {
                speeds.Append(data[i].speed * 3.6f);
                temps.Append(data[i].temperature);

                if (data[i].solarRadiation >= 100)
                    solar.Append(data[i].solarRadiation);
            }
        }

        //skip months with no data at all
        if (speeds.GetSize() == 0 && temps.GetSize() == 0)
            continue;

        anyData = true;
        outfile << monthToString(m) << ",";

        // Wind speed: mean
        if (speeds.GetSize() >= 1)
            outfile << mean(speeds) << "(" << stdev(speeds) << ")";
        outfile << ",";

        //Temperature: mean
        if (temps.GetSize() >= 1)
            outfile << mean(temps) << "(" << stdev(temps) << ")";
        outfile << ",";

        //Solar Radiation
        if (solar.GetSize() > 0)
        {
            float totalKwh = sum(solar) / 6.0f / 1000.0f;
            outfile << totalKwh;
        }

        outfile << endl;
    }

    if (!anyData)
        outfile << "No Data" << endl;

    outfile.close();
    cout << "Output written to WindTempSolar.csv" << endl;
}
