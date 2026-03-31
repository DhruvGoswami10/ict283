// Date.h - Date class interface
// author Dhruv

#ifndef DATE_H
#define DATE_H

	/**
	 * @class Date
	 * @brief Stores a date as day, month, and year
	 *
	 * A reusable Date class that holds date components as integers.
	 *
	 * @author Dhruv
	 * @version 02
	 * @date 20/02/2026
	 */
class Date
{
public:

		/**
		 * @brief Default constructor
		 *
		 * Initialises date to 1/1/2000.
		 */
	Date();

		/**
		 * @brief Parameterised constructor
		 *
		 * @param day - day of the month
		 * @param month - month of the year (1-12)
		 * @param year - the year
		 */
	Date(int day, int month, int year);

		/**
		 * @brief Gets the day of the month
		 * @return int - day of the month
		 */
	int GetDay() const;

		/**
		 * @brief Gets the month of the year
		 * @return int - month (1-12)
		 */
	int GetMonth() const;

		/**
		 * @brief Gets the year
		 * @return int - the year
		 */
	int GetYear() const;

		/**
		 * @brief Sets the day of the month
		 * @param day - day of the month
		 */
	void SetDay(int day);

		/**
		 * @brief Sets the month of the year
		 * @param month - month of the year (1-12)
		 */
	void SetMonth(int month);

		/**
		 * @brief Sets the year
		 * @param year - the year
		 */
	void SetYear(int year);

private:

		/**
		 * @brief Day of the month
		 */
	int day;

		/**
		 * @brief Month of the year (1-12)
		 */
	int month;

		/**
		 * @brief The year
		 */
	int year;
};

#endif // DATE_H
