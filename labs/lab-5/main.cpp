// main.cpp - Lab 5 Exercise 5
// Reads meteorological CSV data, calculates average wind speed
// and sample standard deviation.
// author Dhruv

#include "WindRecType.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>

using namespace std;


int findColumnIndex(const string& headerLine, const string& columnName)
{
    istringstream ss(headerLine);
    string token;
    int index = 0;

    while (getline(ss, token, ','))
    {
        if (token == columnName)
            return index;
        index++;
    }

    return -1;
}


string getField(const string& line, int fieldIndex)
{
    istringstream ss(line);
    string token;

    for (int i = 0; i <= fieldIndex; i++)
    {
        if (!getline(ss, token, ','))
            return "";
    }

    return token;
}


Date parseDate(const string& dateTimeStr)
{
    // format: "31/03/2016 9:00"
    int day, month, year;
    char slash1, slash2;

    istringstream ss(dateTimeStr);
    ss >> day >> slash1 >> month >> slash2 >> year;

    return Date(day, month, year);
}


Time parseTime(const string& dateTimeStr)
{
    // format: "31/03/2016 9:00"
    // find the space, then parse time after it
    int spacePos = dateTimeStr.find(' ');
    string timeStr = dateTimeStr.substr(spacePos + 1);

    int hours, minutes;
    char colon;

    istringstream ss(timeStr);
    ss >> hours >> colon >> minutes;

    return Time(hours, minutes);
}


bool loadData(const string& filename, WindlogType& windData)
{
    ifstream infile(filename.c_str());
    if (!infile)
    {
        cout << "Error: could not open " << filename << endl;
        return false;
    }

    // read header and find column positions
    string headerLine;
    getline(infile, headerLine);

    int wastIndex = findColumnIndex(headerLine, "WAST");
    int speedIndex = findColumnIndex(headerLine, "S");

    if (wastIndex < 0 || speedIndex < 0)
    {
        cout << "Error: could not find required columns" << endl;
        return false;
    }

    // read data rows
    string line;
    while (getline(infile, line))
    {
        if (line.empty())
            continue;

        string dateTimeStr = getField(line, wastIndex);
        string speedStr = getField(line, speedIndex);

        // skip if speed field is empty or N/A
        if (speedStr.empty() || speedStr == "N/A")
            continue;

        WindRecType rec;
        rec.d = parseDate(dateTimeStr);
        rec.t = parseTime(dateTimeStr);

        istringstream speedSS(speedStr);
        speedSS >> rec.speed;

        windData.Append(rec);
    }

    infile.close();
    return true;
}


void writeTestOutput(const WindlogType& windData)
{
    ofstream outfile("testoutput.csv");
    outfile << "date,time,speed" << endl;

    for (int i = 0; i < windData.GetSize(); i++)
    {
        outfile << windData[i].d.GetDay() << "/"
                << windData[i].d.GetMonth() << "/"
                << windData[i].d.GetYear() << ","
                << windData[i].t.GetHours() << ":"
                << windData[i].t.GetMinutes() << ","
                << windData[i].speed << endl;
    }

    outfile.close();
}


float calculateMean(const WindlogType& windData)
{
    float sum = 0;
    for (int i = 0; i < windData.GetSize(); i++)
        sum += windData[i].speed;

    return sum / windData.GetSize();
}


float calculateStdDev(const WindlogType& windData, float mean)
{
    float sumSquaredDiff = 0;
    for (int i = 0; i < windData.GetSize(); i++)
    {
        float diff = windData[i].speed - mean;
        sumSquaredDiff += diff * diff;
    }

    return sqrt(sumSquaredDiff / (windData.GetSize() - 1));
}


int main()
{
    WindlogType windData;

    if (!loadData("data/MetData-31-3.csv", windData))
        return -1;

    cout << "Records loaded: " << windData.GetSize() << endl;

    // write test output for manual verification
    writeTestOutput(windData);
    cout << "Test output written to testoutput.csv" << endl;

    // calculations - convert m/s to km/h (* 3.6)
    float meanSpeed = calculateMean(windData);
    float stddevSpeed = calculateStdDev(windData, meanSpeed);

    float meanSpeedKmh = meanSpeed * 3.6;
    float stddevSpeedKmh = stddevSpeed * 3.6;

    cout << endl;
    cout << "Average wind speed: " << meanSpeedKmh << " km/h" << endl;
    cout << "Sample standard deviation: " << stddevSpeedKmh << " km/h" << endl;
    cout << endl;

    // find records where speed matches the average (within tolerance)
    cout << "Records matching average speed (" << meanSpeed << " m/s):" << endl;

    bool found = false;
    for (int i = 0; i < windData.GetSize(); i++)
    {
        if (fabs(windData[i].speed - meanSpeed) < 0.5)
        {
            cout << "  " << windData[i].d.GetDay() << "/"
                 << windData[i].d.GetMonth() << "/"
                 << windData[i].d.GetYear() << " "
                 << windData[i].t.GetHours() << ":"
                 << (windData[i].t.GetMinutes() < 10 ? "0" : "")
                 << windData[i].t.GetMinutes()
                 << " - " << windData[i].speed << " m/s" << endl;
            found = true;
        }
    }

    if (!found)
        cout << "  No exact matches found." << endl;

    return 0;
}
