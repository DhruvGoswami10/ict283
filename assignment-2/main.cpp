// main.cpp - Assignment 2
// ICT283 Data Structures and Abstractions
//
// High-level algorithm:
//   1. Declare data structures: map<year, records> + BST<year>
//   2. Load all CSV files listed in data/data_source.txt
//   3. Run interactive menu
//
// Input:  data/data_source.txt listing CSV filenames; CSV files in data/
// Output: screen (menu options 1-3); WindTempSolar.csv (option 4)
//
// author Dhruv Goswami
// student ID 35373785

#include <map>
#include "Vector.h"
#include "WeatherRec.h"
#include "BST.h"
#include "DataLoader.h"
#include "Menu.h"

int main()
{
    std::map<int, Vector<WeatherRec>> data;
    BST<int> yearTree;

    if (!LoadAll("data/data_source.txt", data, yearTree))
        return 1;

    Menu menu(data, yearTree);
    menu.Run();

    return 0;
}
