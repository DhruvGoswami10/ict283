// test_runner.cpp - Standalone unit tests for Vector and Statistics
// Tests T01-T12 from the test plan
// author Dhruv

#include "Vector.h"
#include "Statistics.h"

#include <iostream>
#include <cmath>

using namespace std;

int passed = 0;
int failed = 0;

void check(const string& id, bool condition)
{
    if (condition)
    {
        cout << id << ": PASS" << endl;
        passed++;
    }
    else
    {
        cout << id << ": FAIL" << endl;
        failed++;
    }
}

int main()
{
    cout << "--- Vector Unit Tests (T01-T06) ---" << endl << endl;

    // T01: default constructor
    Vector<float> v;
    check("T01 size==0", v.GetSize() == 0);
    check("T01 capacity==10", v.GetCapacity() == 10);

    // T02: Append and retrieve
    v.Append(1.0f);
    v.Append(2.0f);
    v.Append(3.0f);
    check("T02 size==3", v.GetSize() == 3);
    check("T02 v[0]==1.0", v[0] == 1.0f);
    check("T02 v[1]==2.0", v[1] == 2.0f);
    check("T02 v[2]==3.0", v[2] == 3.0f);

    // T03: resize triggers at 11th element
    Vector<float> v3;
    for (int i = 0; i < 11; i++)
        v3.Append(static_cast<float>(i));
    check("T03 size==11", v3.GetSize() == 11);
    check("T03 capacity==20", v3.GetCapacity() == 20);

    // T04: copy constructor (deep copy)
    Vector<float> v4;
    v4.Append(5.0f);
    Vector<float> v4copy(v4);
    v4[0] = 99.0f;
    check("T04 deep copy", v4copy[0] == 5.0f);

    // T05: assignment operator (deep copy)
    Vector<float> v5;
    v5.Append(5.0f);
    Vector<float> v5copy;
    v5copy = v5;
    v5[0] = 99.0f;
    check("T05 deep copy", v5copy[0] == 5.0f);

    // T06: destructor (no crash on scope exit)
    {
        Vector<float> vtemp;
        vtemp.Append(1.0f);
        vtemp.Append(2.0f);
    }
    check("T06 no crash", true);

    cout << endl;
    cout << "--- Statistics Unit Tests (T07-T12) ---" << endl << endl;

    // T07: mean normal case
    Vector<float> d7;
    d7.Append(4.0f);
    d7.Append(6.0f);
    d7.Append(8.0f);
    check("T07 mean({4,6,8})==6.0", fabs(mean(d7) - 6.0f) < 0.01f);

    // T08: mean empty
    Vector<float> d8;
    check("T08 mean({})==0.0", mean(d8) == 0.0f);

    // T09: stdev normal case
    Vector<float> d9;
    d9.Append(1.0f);
    d9.Append(3.0f);
    check("T09 stdev({1,3})~=1.4", fabs(stdev(d9) - 1.4142f) < 0.01f);

    // T10: stdev single element
    Vector<float> d10;
    d10.Append(5.0f);
    check("T10 stdev({5})==0.0", stdev(d10) == 0.0f);

    // T11: sum normal case
    Vector<float> d11;
    d11.Append(1.0f);
    d11.Append(2.0f);
    d11.Append(3.0f);
    check("T11 sum({1,2,3})==6.0", fabs(sum(d11) - 6.0f) < 0.01f);

    // T12: sum empty
    Vector<float> d12;
    check("T12 sum({})==0.0", sum(d12) == 0.0f);

    cout << endl;
    cout << "--- Results: " << passed << " passed, "
         << failed << " failed ---" << endl;

    return failed;
}
