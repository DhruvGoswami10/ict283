// WeatherRec.h - Weather record data structure
// author Dhruv

#ifndef WEATHERREC_H
#define WEATHERREC_H

#include "Date.h"
#include "Time.h"

	/**
	 * @struct WeatherRec
	 * @brief Stores a single weather data record
	 *
	 * Holds one weather data record: date, time, wind speed,
	 * temperature, and solar radiation.
	 *
	 * @author Dhruv
	 * @version 02
	 * @date 28/03/2026
	 */
struct WeatherRec
{
		/// Date of the recording
	Date date;
		/// Time of the recording
	Time time;
		/// Wind speed in metres per second
	float windSpeed;
		/// Ambient air temperature in degrees Celsius
	float temperature;
		/// Solar radiation in Watts per square metre
	float solarRadiation;
};

#endif // WEATHERREC_H
