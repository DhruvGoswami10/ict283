// Date.h - Date class interface
// author Dhruv

#ifndef DATE_H
#define DATE_H

#include <ostream>

	/**
	 * @class Date
	 * @brief Stores a date as day, month, and year
	 *
	 * A reusable Date class that holds date components as integers.
	 * Supports comparison operators and stream output.
	 *
	 * @author Dhruv
	 * @version 03
	 * @date 28/03/2026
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

		/**
		 * @brief Less-than comparison operator
		 * @param other - the Date to compare with
		 * @return bool - true if this date is earlier
		 */
	bool operator<(const Date& other) const;

		/**
		 * @brief Greater-than comparison operator
		 * @param other - the Date to compare with
		 * @return bool - true if this date is later
		 */
	bool operator>(const Date& other) const;

		/**
		 * @brief Equality comparison operator
		 * @param other - the Date to compare with
		 * @return bool - true if dates are equal
		 */
	bool operator==(const Date& other) const;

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

	/**
	 * @brief Stream insertion operator for Date
	 * @param os - the output stream
	 * @param d - the Date to output
	 * @return ostream& - the output stream
	 */
std::ostream& operator<<(std::ostream& os, const Date& d);

#endif // DATE_H
