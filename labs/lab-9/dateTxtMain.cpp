// dateTxtMain.cpp - Project 3: Date BST from a simple text file
// Reads dates from date.txt (D M YYYY format, one per line),
// inserts into BST<Date>, demonstrates tree operations.
// author Dhruv Goswami

#include <iostream>
#include <fstream>
#include "BST.h"
#include "Date.h"

using namespace std;

// Test passing by value (tests copy constructor)
void TestByValue(BST<Date> treeCopy)
{
    cout << "  Passed by value - InOrder: ";
    treeCopy.InOrder();
    cout << endl;
    cout << "  Invariant holds: " << (treeCopy.CheckInvariant() ? "Yes" : "No") << endl;
}

// Test passing by const reference
void TestByReference(const BST<Date>& treeRef)
{
    cout << "  Passed by const ref - InOrder: ";
    treeRef.InOrder();
    cout << endl;
    cout << "  Invariant holds: " << (treeRef.CheckInvariant() ? "Yes" : "No") << endl;
}

int main()
{
    BST<Date> tree;

    // Read dates from file (format: day month year)
    ifstream infile("date.txt");
    if (!infile)
    {
        cout << "Error: could not open date.txt" << endl;
        return 1;
    }

    int day, month, year;
    cout << "Inserting dates:" << endl;

    while (infile >> day >> month >> year)
    {
        Date d(day, month, year);
        cout << "  " << d << endl;
        tree.Insert(d);
    }
    infile.close();

    // Check invariant
    cout << "\nBST invariant holds: "
         << (tree.CheckInvariant() ? "Yes" : "No") << endl;

    // All three traversals (print directly - no function pointers in Lab 9)
    cout << "\nInOrder traversal (chronological):" << endl;
    tree.InOrder();
    cout << endl;

    cout << "\nPreOrder traversal:" << endl;
    tree.PreOrder();
    cout << endl;

    cout << "\nPostOrder traversal:" << endl;
    tree.PostOrder();
    cout << endl;

    // Search tests
    cout << "\nSearch tests:" << endl;
    Date search1(15, 3, 2015);
    Date search2(1, 1, 2020);
    Date search3(99, 99, 9999);

    cout << "  Search " << search1 << ": "
         << (tree.Search(search1) ? "Found" : "Not found") << endl;
    cout << "  Search " << search2 << ": "
         << (tree.Search(search2) ? "Found" : "Not found") << endl;
    cout << "  Search " << search3 << ": "
         << (tree.Search(search3) ? "Found" : "Not found") << endl;

    // Pass by value and reference
    cout << "\nPass by value test:" << endl;
    TestByValue(tree);

    cout << "\nPass by const reference test:" << endl;
    TestByReference(tree);

    // Assignment operator
    cout << "\nAssignment operator test:" << endl;
    BST<Date> tree2;
    tree2 = tree;
    cout << "  Assigned tree InOrder: ";
    tree2.InOrder();
    cout << endl;
    cout << "  Assigned tree invariant: "
         << (tree2.CheckInvariant() ? "Yes" : "No") << endl;

    return 0;
}
