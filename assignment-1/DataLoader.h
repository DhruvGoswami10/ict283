/**
 * @file DataLoader.h
 * @brief CSV data loading for weather records.
 * @author Dhruv
 * @version 01
 * @date 20/02/2026
 */

#ifndef DATALOADER_H
#define DATALOADER_H

#include "Vector.h"
#include "WeatherRec.h"

#include <string>
	/**
	 * @brief Loads weather data from a CSV file into a Vector
	 *
	 * Finds column positions from the CSV header row
	 * and parses each data row into a WeatherRec.
	 *
	 * @param filename - path to the CSV data file
	 * @param data - Vector to populate with weather records
	 * @return bool - true if data loaded successfully
	 */
bool loadData(const std::string& filename, Vector<WeatherRec>& data);

#endif // DATALOADER_H
