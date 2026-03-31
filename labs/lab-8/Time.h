// Time.h - Time class interface
// author Dhruv

#ifndef TIME_H
#define TIME_H

#include <iostream>

	/**
	 * @class Time
	 * @brief Stores a time as hours and minutes
	 *
	 * A reusable Time class that holds time components as integers.
	 * Uses 24-hour format. Supports stream output.
	 *
	 * @author Dhruv
	 * @version 03
	 * @date 28/03/2026
	 */
class Time
{
public:

		/**
		 * @brief Default constructor
		 *
		 * Initialises time to 0:00.
		 */
	Time();

		/**
		 * @brief Parameterised constructor
		 *
		 * @param hours - hours (0-23)
		 * @param minutes - minutes (0-59)
		 */
	Time(int hours, int minutes);

		/**
		 * @brief Gets the hours
		 * @return int - hours (0-23)
		 */
	int GetHours() const;

		/**
		 * @brief Gets the minutes
		 * @return int - minutes (0-59)
		 */
	int GetMinutes() const;

		/**
		 * @brief Sets the hours
		 * @param hours - hours (0-23)
		 */
	void SetHours(int hours);

		/**
		 * @brief Sets the minutes
		 * @param minutes - minutes (0-59)
		 */
	void SetMinutes(int minutes);

private:

		/**
		 * @brief Hours in 24-hour format (0-23)
		 */
	int hours;

		/**
		 * @brief Minutes (0-59)
		 */
	int minutes;
};

	/**
	 * @brief Stream insertion operator for Time
	 * @param os - the output stream
	 * @param t - the Time to output
	 * @return ostream& - the output stream
	 */
std::ostream& operator<<(std::ostream& os, const Time& t);

#endif // TIME_H
