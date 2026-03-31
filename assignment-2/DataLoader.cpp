// DataLoader.cpp - Implementation of multi-file CSV loading
// author Dhruv Goswami
// student ID 35373785

#include "DataLoader.h"
#include "Date.h"
#include "Time.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using std::string;
using std::ifstream;
using std::istringstream;
using std::cout;
using std::endl;
using std::getline;
using std::map;


// Finds the column index of a named header in a CSV header line
static int FindColumnIndex(const string& headerLine, const string& columnName)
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


// Extracts the field at a given column index from a CSV data line
static string GetField(const string& line, int fieldIndex)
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


// Parses the date portion of a "DD/MM/YYYY HH:MM" timestamp string
static Date ParseDate(const string& dateTimeStr)
{
    int day, month, year;
    char slash1, slash2;

    istringstream ss(dateTimeStr);
    ss >> day >> slash1 >> month >> slash2 >> year;

    return Date(day, month, year);
}


// Parses the time portion of a "DD/MM/YYYY HH:MM" timestamp string
static Time ParseTime(const string& dateTimeStr)
{
    size_t spacePos = dateTimeStr.find(' ');
    string timeStr = dateTimeStr.substr(spacePos + 1);

    int hours, minutes;
    char colon;

    istringstream ss(timeStr);
    ss >> hours >> colon >> minutes;

    return Time(hours, minutes);
}


// Trims trailing carriage return, newline, and space characters
static void TrimTrailing(string& s)
{
    while (!s.empty() &&
           (s[s.size() - 1] == '\r' ||
            s[s.size() - 1] == '\n' ||
            s[s.size() - 1] == ' '))
    {
        s.erase(s.size() - 1, 1);
    }
}


// Loads a single CSV file into the data map and year tree
// Skips records where consecutive date-time is repeated (same date+time as previous record)
static bool LoadFile(const string& filename,
                     map<int, Vector<WeatherRec>>& data,
                     BST<int>& yearTree)
{
    ifstream infile(filename.c_str());
    if (!infile)
    {
        cout << "Error: could not open " << filename << endl;
        return false;
    }

    string headerLine;
    getline(infile, headerLine);

    int wastIndex  = FindColumnIndex(headerLine, "WAST");
    int speedIndex = FindColumnIndex(headerLine, "S");
    int tempIndex  = FindColumnIndex(headerLine, "T");
    int srIndex    = FindColumnIndex(headerLine, "SR");

    if (wastIndex < 0 || speedIndex < 0 || tempIndex < 0 || srIndex < 0)
    {
        cout << "Error: required columns not found in " << filename << endl;
        return false;
    }

    // Track the last date+time to skip consecutive duplicates
    Date lastDate;
    Time lastTime;
    bool firstRecord = true;

    string line;
    while (getline(infile, line))
    {
        if (line.empty())
            continue;

        string dateTimeStr = GetField(line, wastIndex);
        if (dateTimeStr.empty())
            continue;

        Date recDate = ParseDate(dateTimeStr);
        Time recTime = ParseTime(dateTimeStr);

        // Skip if same date+time as the last record (consecutive duplicate)
        if (!firstRecord &&
            recDate == lastDate &&
            recTime.GetHours() == lastTime.GetHours() &&
            recTime.GetMinutes() == lastTime.GetMinutes())
        {
            continue;
        }

        firstRecord = false;
        lastDate    = recDate;
        lastTime    = recTime;

        WeatherRec rec;
        rec.date = recDate;
        rec.time = recTime;

        string speedStr = GetField(line, speedIndex);
        string tempStr  = GetField(line, tempIndex);
        string srStr    = GetField(line, srIndex);

        if (!speedStr.empty() && speedStr != "N/A")
        {
            istringstream ss(speedStr);
            ss >> rec.speed;
        }
        else
            rec.speed = 0.0f;

        if (!tempStr.empty() && tempStr != "N/A")
        {
            istringstream ss(tempStr);
            ss >> rec.temperature;
        }
        else
            rec.temperature = 0.0f;

        if (!srStr.empty() && srStr != "N/A")
        {
            istringstream ss(srStr);
            ss >> rec.solarRadiation;
        }
        else
            rec.solarRadiation = 0.0f;

        int year = rec.date.GetYear();
        data[year].Append(rec);
        yearTree.Insert(year);
    }

    infile.close();
    return true;
}


bool LoadAll(const string& sourceFile,
             map<int, Vector<WeatherRec>>& data,
             BST<int>& yearTree)
{
    ifstream sf(sourceFile.c_str());
    if (!sf)
    {
        cout << "Error: could not open " << sourceFile << endl;
        return false;
    }

    string filename;
    while (getline(sf, filename))
    {
        TrimTrailing(filename);
        if (filename.empty())
            continue;

        string fullPath = "data/" + filename;
        if (!LoadFile(fullPath, data, yearTree))
            return false;

        cout << "Loaded: " << filename << endl;
    }

    sf.close();
    return true;
}
