// DataLoader.cpp - CSV parsing and multi-file data loading implementation
// author Dhruv

#include "DataLoader.h"
#include "Date.h"
#include "Time.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;


// Finds the column position of a named header in a CSV header line
static int findColumnIndex(const string& headerLine, const string& columnName)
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


// Extracts a field at a given column index from a CSV line
static string getField(const string& line, int fieldIndex)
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


// Parses the date portion of a "DD/MM/YYYY HH:MM" string
static Date parseDate(const string& dateTimeStr)
{
    int day, month, year;
    char slash1, slash2;

    istringstream ss(dateTimeStr);
    ss >> day >> slash1 >> month >> slash2 >> year;

    return Date(day, month, year);
}


// Parses the time portion of a "DD/MM/YYYY HH:MM" string
static Time parseTime(const string& dateTimeStr)
{
    size_t spacePos = dateTimeStr.find(' ');
    if (spacePos == string::npos)
        return Time(0, 0);

    string timeStr = dateTimeStr.substr(spacePos + 1);

    int hours, minutes;
    char colon;

    istringstream ss(timeStr);
    ss >> hours >> colon >> minutes;

    return Time(hours, minutes);
}


// Trims trailing whitespace and carriage returns from a string
static void trimRight(string& str)
{
    while (!str.empty() &&
           (str.back() == '\r' || str.back() == '\n' ||
            str.back() == ' '  || str.back() == '\t'))
    {
        str.pop_back();
    }
}


bool readFileList(const string& sourceFile, Vector<string>& filenames)
{
    ifstream infile(sourceFile.c_str());
    if (!infile)
    {
        cout << "Error: could not open " << sourceFile << endl;
        return false;
    }

    string line;
    while (getline(infile, line))
    {
        trimRight(line);
        if (!line.empty())
            filenames.Append(line);
    }

    infile.close();
    return (filenames.GetSize() > 0);
}


bool loadCsvFile(const string& filename, Vector<WeatherRec>& data)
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
    trimRight(headerLine);

    int wastIndex  = findColumnIndex(headerLine, "WAST");
    int speedIndex = findColumnIndex(headerLine, "S");
    int tempIndex  = findColumnIndex(headerLine, "T");
    int srIndex    = findColumnIndex(headerLine, "SR");

    if (wastIndex < 0 || speedIndex < 0 || tempIndex < 0 || srIndex < 0)
    {
        cout << "Error: required columns not found in header of "
             << filename << endl;
        return false;
    }

    // read data rows
    string line;
    while (getline(infile, line))
    {
        trimRight(line);
        if (line.empty())
            continue;

        string dateTimeStr = getField(line, wastIndex);
        string speedStr    = getField(line, speedIndex);
        string tempStr     = getField(line, tempIndex);
        string srStr       = getField(line, srIndex);

        // skip row if date/time is missing
        if (dateTimeStr.empty())
            continue;

        WeatherRec rec;
        rec.date = parseDate(dateTimeStr);
        rec.time = parseTime(dateTimeStr);

        // parse wind speed - skip if N/A or missing
        if (!speedStr.empty() && speedStr != "N/A")
        {
            istringstream ss(speedStr);
            ss >> rec.windSpeed;
        }
        else
            rec.windSpeed = 0;

        // parse temperature - skip if N/A or missing
        if (!tempStr.empty() && tempStr != "N/A")
        {
            istringstream ss(tempStr);
            ss >> rec.temperature;
        }
        else
            rec.temperature = 0;

        // parse solar radiation - skip if N/A or missing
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


bool loadAllData(const string& sourceFile, Vector<WeatherRec>& data)
{
    Vector<string> filenames;
    if (!readFileList(sourceFile, filenames))
        return false;

    bool anyLoaded = false;

    for (int i = 0; i < filenames.GetSize(); i++)
    {
        cout << "Loading: " << filenames[i] << " ... ";
        int before = data.GetSize();

        if (loadCsvFile(filenames[i], data))
        {
            int loaded = data.GetSize() - before;
            cout << loaded << " records" << endl;
            anyLoaded = true;
        }
        else
        {
            cout << "failed" << endl;
        }
    }

    return anyLoaded;
}
