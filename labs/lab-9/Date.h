/**
 * @class Date
 * @brief Stores a date as day, month, and year.
 *
 * A reusable Date class with comparison operators for use
 * with sorted data structures such as BST.
 *
 * @author Dhruv
 * @version 03
 * @date 13/03/2026
 */

#ifndef DATE_H
#define DATE_H

#include <ostream>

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
         * @return int - day
         */
    int GetDay() const;

        /**
         * @brief Gets the month of the year
         * @return int - month (1-12)
         */
    int GetMonth() const;

        /**
         * @brief Gets the year
         * @return int - year
         */
    int GetYear() const;

        /**
         * @brief Sets the day of the month
         * @param day - day of the month
         */
    void SetDay(int day);

        /**
         * @brief Sets the month of the year
         * @param month - month (1-12)
         */
    void SetMonth(int month);

        /**
         * @brief Sets the year
         * @param year - year
         */
    void SetYear(int year);

        /**
         * @brief Less-than comparison (year, then month, then day)
         * @param other - date to compare with
         * @return true if this date is earlier
         */
    bool operator<(const Date& other) const;

        /**
         * @brief Greater-than comparison
         * @param other - date to compare with
         * @return true if this date is later
         */
    bool operator>(const Date& other) const;

        /**
         * @brief Equality comparison
         * @param other - date to compare with
         * @return true if both dates are the same
         */
    bool operator==(const Date& other) const;

private:
    int day;    ///< Day of the month
    int month;  ///< Month of the year (1-12)
    int year;   ///< The year
};

    /**
     * @brief Stream output operator for Date
     *
     * Prints in D/M/YYYY format.
     *
     * @param os - output stream
     * @param date - the date to print
     * @return std::ostream& - the stream
     */
std::ostream& operator<<(std::ostream& os, const Date& date);

#endif // DATE_H
