/**
 * @file Menu.h
 * @brief Menu display and option handlers for weather data queries.
 * @author Dhruv
 * @version 01
 * @date 20/02/2026
 */

#ifndef MENU_H
#define MENU_H

#include "Vector.h"
#include "WeatherRec.h"

	/**
	 * @brief Displays the main menu options to the console
	 */
void displayMenu();

	/**
	 * @brief Option 1: Average wind speed and stdev for a specified month/year
	 *
	 * Prompts user for month and year. Converts m/s to km/h.
	 * Outputs to screen.
	 *
	 * @param data - the loaded weather data
	 */
void option1(const Vector<WeatherRec>& data);

	/**
	 * @brief Option 2: Average temperature and stdev for each month of a year
	 *
	 * Prompts user for year. Outputs all 12 months to screen.
	 *
	 * @param data - the loaded weather data
	 */
void option2(const Vector<WeatherRec>& data);

	/**
	 * @brief Option 3: Total solar radiation for each month of a year
	 *
	 * Prompts user for year. Only uses readings >= 100 W/m2.
	 * Converts W/m2 to kWh/m2. Outputs to screen.
	 *
	 * @param data - the loaded weather data
	 */
void option3(const Vector<WeatherRec>& data);

	/**
	 * @brief Option 4: All stats for each month written to WindTempSolar.csv
	 *
	 * Prompts user for year. Writes wind speed, temperature,
	 * and solar radiation to a CSV file.
	 *
	 * @param data - the loaded weather data
	 */
void option4(const Vector<WeatherRec>& data);

#endif // MENU_H
