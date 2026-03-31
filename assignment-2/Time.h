// Time.h - Time class interface
// author Dhruv

#ifndef TIME_H
#define TIME_H
	/**
	 * @class Time
	 * @brief Stores a time as hours and minutes
	 *
	 * A reusable Time class that holds time components as integers.
	 * Uses 24-hour format. Contains no string handling or I/O formatting.
	 *
	 * @author Dhruv
	 * @version 02
	 * @date 20/02/2026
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

#endif // TIME_H
