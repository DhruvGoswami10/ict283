// REGIST.CPP - Registration class implementation
// This file contains the implementations (bodies) of Registration member
// functions and the friend stream operator functions declared in REGIST.H.

#include "regist.h"

// Default constructor: sets the course count to zero.
// This means a newly created Registration has no courses.
Registration::Registration()
{
    count = 0;
}

// GetCredits: calculates the total credits by iterating through all
// courses in the registration (from index 0 to count-1) and summing
// the credits of each course via Course::GetCredits().
// Returns the accumulated sum.
unsigned Registration::GetCredits() const
{
    unsigned sum = 0;
    for(unsigned i = 0; i < count; i++)
        sum += courses[i].GetCredits();

    return sum;
}

// Stream extraction operator (>>): reads registration data from an input stream.
// This is a friend function, not a method of Registration (no Registration:: prefix).
// It first reads the student ID, semester, and course count from the stream.
// Then it loops 'count' times, reading each Course object using the Course
// stream extraction operator (>>). Each "input >> R.courses[i]" call triggers
// the Course operator>> defined in COURSE.CPP.
// Returns a reference to the input stream to allow chaining.
istream & operator >>( istream & input, Registration & R )
{
    input >> R.studentId >> R.semester >> R.count;

    for(unsigned i = 0; i < R.count; i++)
        input >> R.courses[i];

    return input;
}

// Stream insertion operator (<<): writes registration data to an output stream.
// This is a friend function, not a method of Registration.
// It outputs the student ID and semester with labels, then loops through
// all courses, outputting each one using the Course stream insertion
// operator (<<) defined in COURSE.CPP.
// Returns a reference to the output stream to allow chaining.
ostream & operator <<( ostream & os, const Registration & R )
{
    os << "Student ID: " << R.studentId << '\n'
       << "Semester:   " << R.semester << '\n';

    for(unsigned i = 0; i < R.count; i++)
        os << R.courses[i] << '\n';

    return os;
}
