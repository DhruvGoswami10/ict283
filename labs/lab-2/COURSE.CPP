// COURSE.CPP - Course class implementation
// This file contains the implementations (bodies) of Course member functions
// and the friend stream operator functions declared in COURSE.H.

#include "course.h"

#include <string.h>  // C string library needed here for strncpy.

// Default constructor: initialises the course name to an empty C-string.
// The name is a char array (C-style string), so we set the first character
// to the null terminator to make it an empty string.
Course::Course()
{
    name[0] = '\0';
}

// Parameterised constructor: copies the provided name into the internal
// char array using strncpy (limiting to CourseNameSize to prevent overflow),
// then sets section and credits from the parameters.
Course::Course( const char * nam, char sect,
                unsigned cred )
{
    strncpy( name, nam, CourseNameSize );
    section = sect;
    credits = cred;
}

// Stream extraction operator (>>): reads course data from an input stream.
// This is a friend function (not a member), so it can directly access
// the private members of Course. It reads name, section, and credits
// in that order from the stream, matching the format in rinput.txt.
// Returns a reference to the input stream to allow chaining (e.g., input >> C1 >> C2).
istream & operator >>( istream & input, Course & C )
{
    input >> C.name >> C.section >> C.credits;
    return input;
}

// Stream insertion operator (<<): writes course data to an output stream.
// This is a friend function (not a member), so it can directly access
// the private members of Course. It outputs the name, section, and credits
// in a labelled, formatted layout.
// Returns a reference to the output stream to allow chaining.
ostream & operator <<( ostream & os, const Course & C )
{
    os << "  Course:  " << C.name << '\n'
       << "  Section: " << C.section << '\n'
       << "  Credits: " << C.credits << '\n';
    return os;
}
