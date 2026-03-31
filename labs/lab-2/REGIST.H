/**
 * @file REGIST.H
 * @brief Registration class definition/interface for student registration system.
 *
 * @details This header file declares the Registration class which represents
 *          a student's semester registration. It holds the student ID, semester
 *          number, and an array of Course objects. The class provides accessors
 *          for the total credits and course count, and overloaded stream operators
 *          for reading/writing registration data.
 *
 * @author KRI (original), SMR (modified), Dhruv Goswami (35373785) (Doxygen comments)
 * @version 1.1
 * @date 2026-03-28
 * @bug No known bugs.
 */

#ifndef REGIST_H
#define REGIST_H

#include "course.h"

#include <iostream>

using namespace std;

/// Maximum number of courses a student can register for.
const unsigned MaxCourses = 10;

/**
 * @class Registration
 * @brief Represents a student's registration for a semester.
 *
 * @details A Registration object stores a student ID, semester identifier,
 *          the number of courses enrolled in, and an array of Course objects
 *          (up to MaxCourses). Friend stream operators provide input/output
 *          capabilities for reading from and writing to streams.
 */
class Registration {
public:
    /**
     * @brief Default constructor.
     *
     * @details Initialises the course count to zero. Other member
     *          variables are left with default values.
     *
     * @post count == 0.
     */
    Registration();

    /**
     * @brief Calculate the total credits across all registered courses.
     *
     * @details Iterates through all courses in the registration and
     *          sums their individual credit values.
     *
     * @pre Each Course in the courses array (up to count) must have
     *      valid credit values.
     *
     * @return Total number of credits as an unsigned integer.
     */
    unsigned GetCredits() const;

    /**
     * @brief Get the number of courses in this registration.
     *
     * @return The course count as an unsigned integer.
     */
    unsigned GetCount() const;

    /**
     * @brief Overloaded stream insertion operator for output.
     *
     * @details Writes the student ID, semester, and all course details
     *          to the output stream in a formatted layout.
     *
     * @param os The output stream to write to.
     * @param R  The Registration object to output.
     *
     * @pre os must be a valid output stream.
     * @post Registration information is written to os.
     *
     * @return Reference to the output stream for chaining.
     */
    friend ostream & operator <<( ostream & os, const Registration & R);

    /**
     * @brief Overloaded stream extraction operator for input.
     *
     * @details Reads the student ID, semester, course count, and all
     *          course data from the input stream into the Registration object.
     *
     * @param input The input stream to read from.
     * @param R     The Registration object to populate.
     *
     * @pre input must be a valid input stream containing data in the format:
     *      studentId semester count, followed by count lines of course data.
     * @post R is populated with data read from the stream.
     *
     * @return Reference to the input stream for chaining.
     */
    friend istream & operator >>( istream & input, Registration & R );

private:
    long studentId;             ///< Student ID number.
    unsigned semester;          ///< Semester (year and number combined).
    unsigned count;             ///< Number of courses registered.
    Course courses[MaxCourses]; ///< Array of Course objects.
};

// Inline method implementation kept in header as per original design.

inline unsigned Registration::GetCount() const
{
    return count;
}

#endif
