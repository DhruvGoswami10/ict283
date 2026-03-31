// You need to create this file yourself. It is not created by staruml
// This is the test program and it contains function main()

// This file contains the main program to test the methods
// created by staruml and implemented manually.

// Note that main is not a class. It is a subroutine.

#include "A.h"
#include "B.h"
#include <iostream>
using namespace std;

int main(){

	// Test class A
	cout << "--- Testing Class A ---" << endl;
	A a1;
	a1.set();       // sets a=0, b=0.0
	a1.get();       // should print a = 0, b = 0

	cout << endl;

	// Test class B
	cout << "--- Testing Class B ---" << endl;
	B b1;
	cout << "B after default construction: " << b1 << endl;

	// Test setD and getD
	b1.setD(10);
	cout << "After setD(10), getD() = " << b1.getD() << endl;

	// Test setName
	char testName[] = "TestObj";
	b1.setName(testName);
	cout << "After setName: " << b1 << endl;

	// Test validate
	cout << "validate() = " << (b1.validate() ? "true" : "false") << endl;

	// Test operator++
	++b1;
	cout << "After ++b1, getD() = " << b1.getD() << endl;

	// Test operator+
	B b2;
	b2.setD(5);
	char name2[] = "ObjTwo";
	b2.setName(name2);
	cout << "b2: " << b2 << endl;

	b1 + b2;  // adds b2.d into b1.d
	cout << "After b1 + b2, b1 getD() = " << b1.getD() << endl;

	// Test operator<< (friend)
	cout << "Final b1: " << b1 << endl;
	cout << "Final b2: " << b2 << endl;

	// Test inherited set/get from A
	cout << endl << "--- Testing B inherited from A ---" << endl;
	b1.set();  // calls A::set()
	b1.get();  // calls A::get()

	return 0;
}
