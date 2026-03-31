// main.cpp - Lab 8 Exercise 4
// Extends assignment 1 to read multiple data files.
// author Dhruv Goswami (35373785)

#include "Vector.h"
#include "WeatherRec.h"
#include "DataLoader.h"
#include "Statistics.h"

#include <iostream>
#include <string>

using namespace std;

// Month name lookup for display
static const string MONTH_NAMES[] = {
    "", "January", "February", "March", "April",
    "May", "June", "July", "August", "September",
    "October", "November", "December"
};


	/**
	 * @brief Displays the main menu options
	 */
void showMenu()
{
    cout << "\n--- Weather Data Menu ---" << endl;
    cout << "1. Average wind speed for a month/year" << endl;
    cout << "2. Average temperature for each month of a year" << endl;
    cout << "3. Total solar radiation for each month of a year" << endl;
    cout << "4. Exit" << endl;
    cout << "Choice: ";
}


	/**
	 * @brief Shows average wind speed and stdev for a given month/year
	 *
	 * Wind speed is converted from m/s to km/h (multiply by 3.6).
	 *
	 * @param data - the weather data records
	 */
void showWindSpeedAverage(const Vector<WeatherRec>& data)
{
    int month, year;
    cout << "Enter month (1-12): ";
    cin >> month;
    cout << "Enter year: ";
    cin >> year;

    // collect wind speeds for the given month/year, convert m/s to km/h
    Vector<float> speeds;
    for (int i = 0; i < data.GetSize(); i++)
    {
        if (data[i].date.GetMonth() == month &&
            data[i].date.GetYear() == year)
        {
            speeds.Append(data[i].windSpeed * 3.6f);
        }
    }

    if (speeds.GetSize() == 0)
    {
        cout << MONTH_NAMES[month] << " " << year
             << ": No Data" << endl;
    }
    else
    {
        cout << MONTH_NAMES[month] << " " << year << ": "
             << "Average speed = " << mean(speeds) << " km/h, "
             << "stdev = " << stdev(speeds) << endl;
    }
}


	/**
	 * @brief Shows average temperature and stdev for each month of a year
	 *
	 * @param data - the weather data records
	 */
void showTemperatureByYear(const Vector<WeatherRec>& data)
{
    int year;
    cout << "Enter year: ";
    cin >> year;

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
            cout << MONTH_NAMES[m] << ": No Data" << endl;
        }
        else
        {
            cout << MONTH_NAMES[m] << ": "
                 << "average = " << mean(temps) << " degrees C, "
                 << "stdev = " << stdev(temps) << endl;
        }
    }
}


	/**
	 * @brief Shows total solar radiation for each month of a year
	 *
	 * Only readings >= 100 W/m^2 are included.
	 * Values are converted from W/m^2 to kWh/m^2 by dividing by 6000
	 * (W to kW / 1000, 10-minute intervals so /6 per hour, combined /6000).
	 *
	 * @param data - the weather data records
	 */
void showSolarRadiationByYear(const Vector<WeatherRec>& data)
{
    int year;
    cout << "Enter year: ";
    cin >> year;

    cout << year << endl;

    for (int m = 1; m <= 12; m++)
    {
        Vector<float> srValues;
        for (int i = 0; i < data.GetSize(); i++)
        {
            if (data[i].date.GetMonth() == m &&
                data[i].date.GetYear() == year &&
                data[i].solarRadiation >= 100)
            {
                // convert W/m^2 (10-min sample) to kWh/m^2
                srValues.Append(data[i].solarRadiation / 6000.0f);
            }
        }

        if (srValues.GetSize() == 0)
        {
            cout << MONTH_NAMES[m] << ": No Data" << endl;
        }
        else
        {
            cout << MONTH_NAMES[m] << ": "
                 << "total = " << sum(srValues) << " kWh/m^2" << endl;
        }
    }
}


int main()
{
    Vector<WeatherRec> data;

    if (!loadAllData("data/data_source.txt", data))
    {
        cout << "Error: no data loaded." << endl;
        return -1;
    }

    cout << "\nTotal records loaded: " << data.GetSize() << endl;

    // menu loop
    int choice = 0;
    while (choice != 4)
    {
        showMenu();
        cin >> choice;

        switch (choice)
        {
            case 1: showWindSpeedAverage(data);      break;
            case 2: showTemperatureByYear(data);     break;
            case 3: showSolarRadiationByYear(data);  break;
            case 4: cout << "Goodbye." << endl;      break;
            default: cout << "Invalid choice." << endl;
        }
    }

    return 0;
}
