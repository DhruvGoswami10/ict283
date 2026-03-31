// DataLoader.cpp - CSV parsing and data loading implementation
// author Dhruv

#include "DataLoader.h"
#include "Date.h"
#include "Time.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;


//Finds the column position of a named header in a CSV header line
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


//extracts a field at a given column index from a CSV line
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


//parses the date portion of a "DD/MM/YYYY HH:MM" string
Date parseDate(const string& dateTimeStr)
{
    int day, month, year;
    char slash1, slash2;

    istringstream ss(dateTimeStr);
    ss >> day >> slash1 >> month >> slash2 >> year;

    return Date(day, month, year);
}


//Parses the time portion of a "DD/MM/YYYY HH:MM" string
Time parseTime(const string& dateTimeStr)
{
    size_t spacePos = dateTimeStr.find(' ');
    string timeStr = dateTimeStr.substr(spacePos + 1);

    int hours, minutes;
    char colon;

    istringstream ss(timeStr);
    ss >> hours >> colon >> minutes;

    return Time(hours, minutes);
}


bool loadData(const string& filename, Vector<WeatherRec>& data)
{
    ifstream infile(filename.c_str());
    if (!infile)
    {
        cout << "Error: could not open " << filename << endl;
        return false;
    }

    // read header and find column positions dynamically
    string headerLine;
    getline(infile, headerLine);

    int wastIndex  = findColumnIndex(headerLine, "WAST");
    int speedIndex = findColumnIndex(headerLine, "S");
    int tempIndex  = findColumnIndex(headerLine, "T");
    int srIndex    = findColumnIndex(headerLine, "SR");

    if (wastIndex < 0 || speedIndex < 0 || tempIndex < 0 || srIndex < 0)
    {
        cout << "Error: required columns not found in header" << endl;
        return false;
    }

    //read data rows
    string line;
    while (getline(infile, line))
    {
        if (line.empty())
            continue;

        string dateTimeStr = getField(line, wastIndex);
        string speedStr    = getField(line, speedIndex);
        string tempStr     = getField(line, tempIndex);
        string srStr       = getField(line, srIndex);

        //Skip Row if date/time is missing
        if (dateTimeStr.empty())
            continue;

        WeatherRec rec;
        rec.date = parseDate(dateTimeStr);
        rec.time = parseTime(dateTimeStr);

        //parse speed
        if (!speedStr.empty() && speedStr != "N/A")
        {
            istringstream ss(speedStr);
            ss >> rec.speed;
        }
        else
            rec.speed = 0;

        // Parse temperature
        if (!tempStr.empty() && tempStr != "N/A")
        {
            istringstream ss(tempStr);
            ss >> rec.temperature;
        }
        else
            rec.temperature = 0;

        //parse solar radiation
        if (!srStr.empty() && srStr != "N/A")
        {
            istringstream ss(srStr);
            ss >> rec.solarRadiation;
        }
        else
            rec.solarRadiation = 0;

        data.Append(rec);
    }

    infile.close();
    return true;
}
