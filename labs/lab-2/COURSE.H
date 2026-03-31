/**
 * @file COURSE.H
 * @brief Course class definition/interface for student registration system.
 *
 * @details This header file declares the Course class which represents a single
 *          academic course with a name, section letter, and number of credits.
 *          The class provides constructors, accessors, mutators, and overloaded
 *          stream operators for input and output. The course name is stored as
 *          a C-style string (char array) of fixed maximum size.
 *
 * @author KRI (original), SMR (modified), Dhruv Goswami (35373785) (Doxygen comments)
 * @version 1.1
 * @date 2026-03-28
 * @bug No known bugs.
 */

#ifndef COURSE_H
#define COURSE_H

#include <iostream>

using namespace std;

/// Maximum number of characters (including null terminator) for a course name.
const unsigned CourseNameSize = 10;

/**
 * @class Course
 * @brief Represents a single academic course.
 *
 * @details A Course object stores a course name (C-style string), a section
 *          letter (which can represent enrolment mode), and the number of
 *          credits for the course. Friend stream operators allow direct
 *          reading from and writing to streams.
 */
class Course {
public:
    /**
     * @brief Default constructor.
     *
     * @details Initialises the course name to an empty C-string.
     *          Section and credits are left with default values.
     *
     * @post name[0] == '\\0'.
     */
    Course();

    /**
     * @brief Parameterised constructor.
     *
     * @details Constructs a Course from a name, section letter, and number
     *          of credits. The name is copied using strncpy up to
     *          CourseNameSize characters.
     *
     * @param nam  Pointer to a C-string containing the course name.
     * @param sect Section letter for the course.
     * @param cred Number of credits for the course.
     *
     * @pre nam must point to a valid null-terminated C-string.
     * @post Course is initialised with the given name, section, and credits.
     */
    Course( const char * nam, char sect, unsigned cred );

    /**
     * @brief Get the number of credits for this course.
     *
     * @return The number of credits as an unsigned integer.
     */
    unsigned GetCredits() const;

    /**
     * @brief Set the number of credits for this course.
     *
     * @param cred The new number of credits.
     *
     * @post credits == cred.
     */
    void SetCredits( unsigned cred );

    /**
     * @brief Overloaded stream insertion operator for output.
     *
     * @details Writes the course name, section, and credits to the
     *          output stream in a formatted layout.
     *
     * @param os The output stream to write to.
     * @param C  The Course object to output.
     *
     * @pre os must be a valid output stream.
     * @post Course information is written to os.
     *
     * @return Reference to the output stream for chaining.
     */
    friend ostream & operator <<( ostream & os, const Course & C );

    /**
     * @brief Overloaded stream extraction operator for input.
     *
     * @details Reads the course name, section letter, and credits
     *          from the input stream into the Course object.
     *
     * @param input The input stream to read from.
     * @param C     The Course object to populate.
     *
     * @pre input must be a valid input stream with data in the format:
     *      name section credits.
     * @post C is populated with data read from the stream.
     *
     * @return Reference to the input stream for chaining.
     */
    friend istream & operator >>( istream & input, Course & C );

private:
    char name[CourseNameSize];  ///< Course name stored as a C-style string.
    char section;              ///< Section letter (can represent enrolment mode).
    int  credits;              ///< Number of credits for the course.
};

// Inline method implementations kept in header as per original design.
// Inlining is justified only with empirical evidence of performance benefit.

inline unsigned Course::GetCredits() const
{
    return credits;
}

inline void Course::SetCredits( unsigned cred )
{
    credits = cred;
}

#endif
