#ifndef REGIST_H
#define REGIST_H

#include "Result.h"

#include <iostream>

const int MaxResults = 10;

    /**
     * @class Registration
     * @brief Stores a student's unit registration for a semester
     *
     * Contains a student ID, semester, and a collection of
     * Result objects representing unit enrolments and results.
     *
     * @author Dhruv
     * @version 01
     * @date 10/02/2026
     */
class Registration {
public:

        /**
         * @brief Default constructor
         *
         * Initialises student ID, semester, and count to zero.
         */
    Registration();

        /**
         * @brief Gets the student ID
         * @return long - the student ID number
         */
    long GetStudentId() const;

        /**
         * @brief Gets the semester
         * @return int - the semester number
         */
    int GetSemester() const;

        /**
         * @brief Gets the total number of credits across all results
         * @return int - total credits
         */
    int GetCredits() const;

        /**
         * @brief Gets the number of results
         * @return int - result count
         */
    int GetCount() const;

        /**
         * @brief Gets a result at a given index
         *
         * @param index - position of the result (0-based)
         * @return const Result& - the result at that index
         * @pre index must be >= 0 and < GetCount()
         */
    const Result& GetResult(int index) const;

        /**
         * @brief Sets the student ID
         * @param id - the student ID number
         */
    void SetStudentId(long id);

        /**
         * @brief Sets the semester
         * @param semester - the semester number
         */
    void SetSemester(int semester);

        /**
         * @brief Sets the result count
         * @param count - number of results
         */
    void SetCount(int count);

        /**
         * @brief Sets a result at a given index
         *
         * @param index - position to set (0-based)
         * @param r - the result to store
         * @pre index must be >= 0 and < MaxResults
         */
    void SetResult(int index, const Result& r);

private:
    long studentId;
    int semester;
    int count;
    Result results[MaxResults];
};

    /**
     * @brief Outputs registration information to a stream
     *
     * Outputs student ID, semester, and all results.
     * Non-member, non-friend function using public getters only.
     *
     * @param os - the output stream
     * @param r - the registration to output
     * @return std::ostream& - the output stream
     */
std::ostream& operator<<(std::ostream& os, const Registration& r);

    /**
     * @brief Reads registration information from a stream
     *
     * Reads student ID, semester, count, then each result.
     * Non-member, non-friend function using public setters only.
     *
     * @param input - the input stream
     * @param r - the registration to read into
     * @return std::istream& - the input stream
     */
std::istream& operator>>(std::istream& input, Registration& r);

#endif // REGIST_H
