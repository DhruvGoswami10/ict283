#ifndef RESULT_H
#define RESULT_H

#include "Unit.h"
#include "Date.h"

#include <iostream>

    /**
     * @class Result
     * @brief Stores a unit result with marks and date
     *
     * Contains a Unit object, the marks obtained for that unit,
     * and the Date the marks were obtained. Result does not
     * access Unit internals directly, it delegates to Unit
     * through public methods.
     *
     * @author Dhruv
     * @version 01
     * @date 10/02/2026
     */
class Result {
public:

        /**
         * @brief Default constructor
         *
         * Initialises marks to zero with default Unit and Date.
         */
    Result();

        /**
         * @brief Parameterised constructor
         *
         * @param unit - the unit for this result
         * @param marks - marks obtained
         * @param date - date the marks were obtained
         */
    Result(const Unit& unit, int marks, const Date& date);

        /**
         * @brief Gets the unit
         * @return const Unit& - the unit
         */
    const Unit& GetUnit() const;

        /**
         * @brief Gets the marks obtained
         * @return int - the marks
         */
    int GetMarks() const;

        /**
         * @brief Gets the date the marks were obtained
         * @return const Date& - the date
         */
    const Date& GetDate() const;

        /**
         * @brief Gets the credits for this result
         *
         * Delegates to the contained Unit object.
         *
         * @return int - number of credits
         */
    int GetCredits() const;

        /**
         * @brief Sets the unit
         * @param unit - the unit
         */
    void SetUnit(const Unit& unit);

        /**
         * @brief Sets the marks obtained
         * @param marks - the marks
         */
    void SetMarks(int marks);

        /**
         * @brief Sets the date the marks were obtained
         * @param date - the date
         */
    void SetDate(const Date& date);

private:
    Unit unit;
    int marks;
    Date date;
};

    /**
     * @brief Outputs result information to a stream
     *
     * Outputs unit information (delegated to Unit operator<<),
     * marks, and date with month as a string name.
     * Non-member, non-friend function using public getters only.
     *
     * @param os - the output stream
     * @param r - the result to output
     * @return std::ostream& - the output stream
     */
std::ostream& operator<<(std::ostream& os, const Result& r);

    /**
     * @brief Reads result information from a stream
     *
     * Reads unit data (delegated to Unit operator>>),
     * then marks, day, month, year.
     * Non-member, non-friend function using public setters only.
     *
     * @param input - the input stream
     * @param r - the result to read into
     * @return std::istream& - the input stream
     */
std::istream& operator>>(std::istream& input, Result& r);

#endif // RESULT_H
