// DataLoader.h - Loads weather data from multiple CSV files
//
// Reads data_source.txt, loads each listed CSV file, inserts records
// into map<year, Vector<WeatherRec>> and inserts unique years into BST.
//
// author Dhruv Goswami
// student ID 35373785

#ifndef DATALOADER_H
#define DATALOADER_H

#include <map>
#include <string>
#include "Vector.h"
#include "WeatherRec.h"
#include "BST.h"

    /**
     * @brief Loads all CSV files listed in a source file into the data map and year tree
     *
     * Reads each filename from sourceFile, loads each CSV, inserts records
     * into data keyed by year, and inserts each unique year into yearTree.
     *
     * @param sourceFile - path to the file listing CSV filenames (one per line)
     * @param data - map from year to Vector of WeatherRec records
     * @param yearTree - BST of unique years encountered
     * @return true if all files loaded successfully
     */
bool LoadAll(const std::string& sourceFile,
             std::map<int, Vector<WeatherRec>>& data,
             BST<int>& yearTree);

#endif // DATALOADER_H
