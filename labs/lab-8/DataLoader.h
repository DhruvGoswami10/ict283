/**
 * @file DataLoader.h
 * @brief CSV data loading for weather records from multiple files.
 * @author Dhruv
 * @version 02
 * @date 28/03/2026
 */

#ifndef DATALOADER_H
#define DATALOADER_H

#include "Vector.h"
#include "WeatherRec.h"

#include <string>

	/**
	 * @brief Reads filenames from data_source.txt
	 *
	 * Opens the given source file and reads each line as a CSV
	 * filename to be loaded.
	 *
	 * @param sourceFile - path to the data source file
	 * @param filenames - Vector to populate with filenames
	 * @return bool - true if source file was read successfully
	 */
bool readFileList(const std::string& sourceFile, Vector<std::string>& filenames);

	/**
	 * @brief Loads weather data from a single CSV file into a Vector
	 *
	 * Finds column positions from the CSV header row
	 * and parses each data row into a WeatherRec.
	 * Skips rows with missing or N/A values.
	 *
	 * @param filename - path to the CSV data file
	 * @param data - Vector to append weather records to
	 * @return bool - true if data loaded successfully
	 */
bool loadCsvFile(const std::string& filename, Vector<WeatherRec>& data);

	/**
	 * @brief Loads weather data from all files listed in data_source.txt
	 *
	 * Reads the file list from sourceFile, then loads each CSV file.
	 *
	 * @param sourceFile - path to the data source file
	 * @param data - Vector to populate with all weather records
	 * @return bool - true if at least one file loaded successfully
	 */
bool loadAllData(const std::string& sourceFile, Vector<WeatherRec>& data);

#endif // DATALOADER_H
