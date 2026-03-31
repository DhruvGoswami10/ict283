// MAIN.CPP - Case Study, Student Registration main program
// Count the number of courses taken by the student, calculate total credits.
//
// High-level algorithm:
// 1. Open input file "rinput.txt" for reading; abort if file cannot be opened.
// 2. Create a default Registration object R (count initialised to 0).
// 3. Read registration data from the file into R using operator>>.
//    - operator>>(istream&, Registration&) reads studentId, semester, count.
//    - It then loops count times, calling operator>>(istream&, Course&)
//      for each course, which reads name, section, and credits.
// 4. Open output file "routput.txt" for writing.
// 5. Write R to the output file using operator<<.
//    - operator<<(ostream&, Registration&) writes studentId and semester,
//      then loops through each course calling operator<<(ostream&, Course&)
//      which writes name, section, and credits.
// 6. Also write the number of courses and total credits to the output file.
//    - GetCount() returns the course count.
//    - GetCredits() iterates through all courses, summing their credits.
// 7. Create a standalone Course object, modify its credits, and display it.
// 8. Return 0 to indicate successful completion.
//
// Program control flow summary:
//   main -> operator>>(istream, Registration) -> operator>>(istream, Course)  [input]
//   main -> operator<<(ostream, Registration) -> operator<<(ostream, Course)  [output]
//   main -> Registration::GetCount()                                          [count]
//   main -> Registration::GetCredits() -> Course::GetCredits()                [credits]
//   main -> Course(name, sect, cred) constructor                              [create]
//   main -> Course::SetCredits()                                              [modify]
//   main -> operator<<(ostream, Course)                                       [display]
//
// author KRI
// modified smr

#include "course.h"  // Course class declaration/interface
#include "regist.h"  // Registration class declaration/interface

#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    // Open the input file stream. "rinput.txt" must exist in the working directory.
    ifstream infile( "rinput.txt" );
    if( !infile ) return -1;  // Exit with error if file cannot be opened.

    // Create a Registration object on the runtime stack (not on the heap).
    // The default constructor sets count to 0.
    Registration R;

    // Read registration data from file into R.
    // This calls operator>>(istream&, Registration&) in REGIST.CPP,
    // which in turn calls operator>>(istream&, Course&) in COURSE.CPP
    // for each course in the file.
    infile >> R;

    // Open the output file stream to write results.
    ofstream ofile( "routput.txt" );

    // Write the registration details and summary to the output file.
    // operator<<(ostream&, Registration&) is called first, which internally
    // calls operator<<(ostream&, Course&) for each course.
    // Then GetCount() and GetCredits() are called to output the summary.
    ofile << R
          << "Number of courses = " << R.GetCount() << '\n'
          << "Total credits     = " << R.GetCredits() << '\n';

    // Demonstrate creating a Course directly using the parameterised constructor,
    // modifying its credits with SetCredits(), and displaying it to cout
    // using operator<<(ostream&, Course&).
    Course aCourse( "MTH_3020", 'B', 2 );
    aCourse.SetCredits( 5 );
    cout << aCourse << endl;

    return 0;
}
