// main.cpp - Assignment 1
// author Dhruv

#include "Vector.h"
#include "WeatherRec.h"
#include "DataLoader.h"
#include "Menu.h"

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
    // read data file name from data_source.txt
    ifstream sourceFile("data/data_source.txt");
    if (!sourceFile)
    {
        cout << "Error: could not open data/data_source.txt" << endl;
        return -1;
    }

    string dataFilename;
    getline(sourceFile, dataFilename);
    sourceFile.close();

    // trim trailing whitespace/newline
    while (!dataFilename.empty() &&
           (dataFilename.back() == '\r' ||
            dataFilename.back() == '\n' ||
            dataFilename.back() == ' '))
    {
        dataFilename.pop_back();
    }

    // load all weather data
    Vector<WeatherRec> data;
    if (!loadData("data/" + dataFilename, data))
        return -1;

    cout << "Loaded " << data.GetSize() << " records from "
         << dataFilename << endl;

    // menu loop
    int choice = 0;
    while (choice != 5)
    {
        displayMenu();
        cin >> choice;

        switch (choice)
        {
            case 1: option1(data); break;
            case 2: option2(data); break;
            case 3: option3(data); break;
            case 4: option4(data); break;
            case 5: cout << "Goodbye." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    }

    return 0;
}
