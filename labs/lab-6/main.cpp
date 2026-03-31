// main.cpp - Lab 6: Unit test Vector<T> template class
// Tests Vector with int, float, Date, and pass by value/ref/const ref.
// This lab ensures Vector is ready for assignment 1.
//
// author Dhruv Goswami
// student ID 35373785

#include <iostream>
#include <fstream>
#include "Vector.h"
#include "Date.h"

using namespace std;

// Print a Vector of any type to screen
template <class T>
void printVec(const Vector<T>& vec)
{
    for (int i = 0; i < vec.GetSize(); i++)
    {
        cout << vec[i];
        if (i < vec.GetSize() - 1)
            cout << ", ";
    }
    cout << endl;
}

// Test pass by value (copy constructor)
template <class T>
int testByValue(Vector<T> vecCopy)
{
    cout << "  [By value] Size = " << vecCopy.GetSize() << ", contents: ";
    printVec(vecCopy);
    return 0;
}

// Test pass by const reference
template <class T>
int testByConstRef(const Vector<T>& vecRef)
{
    cout << "  [By const ref] Size = " << vecRef.GetSize() << ", contents: ";
    printVec(vecRef);
    return 0;
}

// Test pass by reference
template <class T>
int testByRef(Vector<T>& vecRef)
{
    cout << "  [By ref] Size = " << vecRef.GetSize() << ", contents: ";
    printVec(vecRef);
    return 0;
}

// Test 1: Vector<int>
int testIntVec()
{
    cout << "=== Test 1: Vector<int> ===" << endl;

    Vector<int> vec;
    cout << "Empty vector size: " << vec.GetSize() << endl;

    // Append values
    for (int i = 1; i <= 10; i++)
        vec.Append(i * 10);

    cout << "After appending 10 values: size = " << vec.GetSize() << endl;
    cout << "Contents: ";
    printVec(vec);

    // operator[] read
    cout << "vec[0] = " << vec[0] << ", vec[4] = " << vec[4]
         << ", vec[9] = " << vec[9] << endl;

    // operator[] write
    vec[0] = 999;
    cout << "After vec[0] = 999: vec[0] = " << vec[0] << endl;

    // Copy constructor
    cout << "\nCopy constructor test:" << endl;
    Vector<int> vec2(vec);
    cout << "  Copied vector: ";
    printVec(vec2);
    vec2[0] = 111;
    cout << "  After modifying copy[0]=111, original[0]=" << vec[0]
         << " (should be 999)" << endl;

    // Assignment operator
    cout << "\nAssignment operator test:" << endl;
    Vector<int> vec3;
    vec3 = vec;
    cout << "  Assigned vector: ";
    printVec(vec3);
    vec3.Append(888);
    cout << "  After appending to assigned: size=" << vec3.GetSize()
         << ", original size=" << vec.GetSize() << endl;

    // Pass by value/ref/const ref
    cout << "\nPass by value:" << endl;
    testByValue(vec);
    cout << "Pass by const ref:" << endl;
    testByConstRef(vec);
    cout << "Pass by ref:" << endl;
    testByRef(vec);

    cout << endl;
    return 0;
}

// Test 2: Vector<float> (needed for statistics in assignment)
int testFloatVec()
{
    cout << "=== Test 2: Vector<float> ===" << endl;

    Vector<float> vec;
    float values[] = {1.5f, 2.3f, 3.7f, 4.1f, 5.9f, 6.2f, 7.8f};
    for (int i = 0; i < 7; i++)
        vec.Append(values[i]);

    cout << "Size: " << vec.GetSize() << endl;
    cout << "Contents: ";
    printVec(vec);

    // Calculate mean manually
    float sum = 0;
    for (int i = 0; i < vec.GetSize(); i++)
        sum += vec[i];

    cout << "Mean: " << sum / vec.GetSize() << endl;

    cout << endl;
    return 0;
}

// Test 3: Vector<Date>
int testDateVec()
{
    cout << "=== Test 3: Vector<Date> ===" << endl;

    Vector<Date> vec;

    // Read dates from file
    ifstream infile("dates.txt");
    if (!infile)
    {
        cout << "Warning: could not open dates.txt, using hardcoded dates" << endl;
        vec.Append(Date(1, 1, 2020));
        vec.Append(Date(15, 6, 2021));
        vec.Append(Date(28, 2, 2019));
        vec.Append(Date(31, 12, 2025));
    }
    else
    {
        int dd, mm, yy;
        char sep;
        while (infile >> dd >> sep >> mm >> sep >> yy)
        {
            vec.Append(Date(dd, mm, yy));
        }
        infile.close();
    }

    cout << "Size: " << vec.GetSize() << endl;
    cout << "Contents: ";
    printVec(vec);

    // Pass by value (copy ctor fires)
    cout << "\nPass by value:" << endl;
    testByValue(vec);

    // Pass by const ref
    cout << "Pass by const ref:" << endl;
    testByConstRef(vec);

    cout << endl;
    return 0;
}

// Test 4: Resize stress test
int testResize()
{
    cout << "=== Test 4: Resize stress test ===" << endl;

    Vector<int> vec;
    for (int i = 0; i < 100; i++)
        vec.Append(i);

    cout << "After inserting 100 items: size = " << vec.GetSize() << endl;
    cout << "First: " << vec[0] << ", Last: " << vec[99] << endl;

    // Verify all values correct
    bool allCorrect = true;
    for (int i = 0; i < 100; i++)
    {
        if (vec[i] != i)
        {
            allCorrect = false;
            break;
        }
    }
    cout << "All values correct: " << (allCorrect ? "Yes" : "No") << endl;

    cout << endl;
    return 0;
}

int main()
{
    testIntVec();
    testFloatVec();
    testDateVec();
    testResize();

    cout << "All Vector tests complete." << endl;

    return 0;
}
