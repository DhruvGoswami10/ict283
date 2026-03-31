// dateCSVMain.cpp - Project 2: Date BST from weather CSV data
// Reads dates from the weather station CSV file (via data_source.txt),
// inserts unique dates into BST<Date>, demonstrates tree operations.
// author Dhruv Goswami

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "BST.h"
#include "Date.h"

using namespace std;

// Find which column a header name is in
int FindColumn(const string& headerLine, const string& name)
{
    stringstream ss(headerLine);
    string token;
    int index = 0;

    while (getline(ss, token, ','))
    {
        int start = 0;
        int end = (int)token.length() - 1;
        while (start <= end && isspace(token[start])) start++;
        while (end >= start && isspace(token[end])) end--;
        string trimmed = token.substr(start, end - start + 1);

        if (trimmed == name)
            return index;

        index++;
    }
    return -1;
}

// Get the Nth comma-separated field from a line
string GetField(const string& line, int col)
{
    stringstream ss(line);
    string token;
    int index = 0;

    while (getline(ss, token, ','))
    {
        if (index == col)
            return token;
        index++;
    }
    return "";
}

// Parse a date from the WAST field (format: D/MM/YYYY HH:MM)
Date ParseDateFromWAST(const string& wast)
{
    int day = 0, month = 0, year = 0;
    char sep;

    stringstream ss(wast);
    ss >> day >> sep >> month >> sep >> year;

    return Date(day, month, year);
}

int main()
{
    // Read filename from data_source.txt
    ifstream sourceFile("data/data_source.txt");
    if (!sourceFile)
    {
        cout << "Error: could not open data/data_source.txt" << endl;
        return 1;
    }

    string filename;
    getline(sourceFile, filename);
    sourceFile.close();

    // Trim trailing whitespace / carriage return
    while (!filename.empty() && (filename.back() == '\r' || filename.back() == '\n'
           || filename.back() == ' '))
        filename.pop_back();

    // Open the CSV file
    ifstream csv("data/" + filename);
    if (!csv)
    {
        cout << "Error: could not open data/" << filename << endl;
        return 1;
    }

    // Read header and find the WAST column
    string header;
    getline(csv, header);
    int wastCol = FindColumn(header, "WAST");

    if (wastCol == -1)
    {
        cout << "Error: WAST column not found in CSV header" << endl;
        return 1;
    }

    // Read each row, extract date, insert into BST
    BST<Date> tree;
    string line;
    int insertCount = 0;

    while (getline(csv, line))
    {
        if (line.empty())
            continue;

        string wastField = GetField(line, wastCol);
        if (wastField.empty())
            continue;

        Date d = ParseDateFromWAST(wastField);

        if (d.GetYear() > 0)
        {
            tree.Insert(d); // duplicates are ignored by BST
            insertCount++;
        }
    }
    csv.close();

    cout << "Processed " << insertCount << " rows from " << filename << endl;
    cout << "BST invariant holds: "
         << (tree.CheckInvariant() ? "Yes" : "No") << endl;

    // Traversals print directly (no function pointers in Lab 9)
    cout << "\nInOrder traversal (chronological):" << endl;
    tree.InOrder();
    cout << endl;

    cout << "\nPreOrder traversal:" << endl;
    tree.PreOrder();
    cout << endl;

    cout << "\nPostOrder traversal:" << endl;
    tree.PostOrder();
    cout << endl;

    // Search for some dates
    cout << "\nSearch tests:" << endl;
    Date searchDates[] = {
        Date(1, 3, 2015),
        Date(15, 6, 2015),
        Date(25, 12, 2015),
        Date(1, 1, 2020)
    };

    for (int i = 0; i < 4; i++)
    {
        cout << "  Search " << searchDates[i] << ": "
             << (tree.Search(searchDates[i]) ? "Found" : "Not found") << endl;
    }

    return 0;
}
