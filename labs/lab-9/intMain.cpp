// intMain.cpp - Project 1: Integer BST test program
// Reads integers from int_data.txt, inserts into BST<int>,
// demonstrates all tree operations.
// author Dhruv Goswami

#include <iostream>
#include <fstream>
#include "BST.h"

using namespace std;

// Test passing BST by value (copy constructor is called)
void TestByValue(BST<int> treeCopy)
{
    cout << "  Passed by value - InOrder: ";
    treeCopy.InOrder();
    cout << endl;
    cout << "  Invariant holds: " << (treeCopy.CheckInvariant() ? "Yes" : "No") << endl;
}

// Test passing BST by const reference
void TestByReference(const BST<int>& treeRef)
{
    cout << "  Passed by const ref - InOrder: ";
    treeRef.InOrder();
    cout << endl;
    cout << "  Invariant holds: " << (treeRef.CheckInvariant() ? "Yes" : "No") << endl;
}

int main()
{
    BST<int> tree;

    cout << "Empty tree: IsEmpty = " << (tree.IsEmpty() ? "Yes" : "No") << endl;

    // Read integers from file and insert
    ifstream infile("int_data.txt");
    if (!infile)
    {
        cout << "Error: could not open int_data.txt" << endl;
        return 1;
    }

    int value;
    cout << "Inserting values: ";
    while (infile >> value)
    {
        cout << value << " ";
        tree.Insert(value);
    }
    infile.close();
    cout << endl;

    cout << "After insert: IsEmpty = " << (tree.IsEmpty() ? "Yes" : "No") << endl;
    cout << "BST invariant holds: " << (tree.CheckInvariant() ? "Yes" : "No") << endl;

    // Demonstrate all three traversals (print directly)
    cout << "\nInOrder traversal:   ";
    tree.InOrder();
    cout << endl;

    cout << "PreOrder traversal:  ";
    tree.PreOrder();
    cout << endl;

    cout << "PostOrder traversal: ";
    tree.PostOrder();
    cout << endl;

    // Search tests
    cout << "\nSearch tests:" << endl;
    int searchValues[] = {50, 20, 75, 99, 10};
    for (int i = 0; i < 5; i++)
    {
        cout << "  Search " << searchValues[i] << ": "
             << (tree.Search(searchValues[i]) ? "Found" : "Not found") << endl;
    }

    // Pass by value (copy constructor fires, original unaffected)
    cout << "\nPass by value test:" << endl;
    TestByValue(tree);

    // Pass by const reference
    cout << "\nPass by const reference test:" << endl;
    TestByReference(tree);

    // Assignment operator
    cout << "\nAssignment operator test:" << endl;
    BST<int> tree2;
    tree2 = tree;
    cout << "  Assigned tree InOrder: ";
    tree2.InOrder();
    cout << endl;
    cout << "  Assigned tree invariant: "
         << (tree2.CheckInvariant() ? "Yes" : "No") << endl;

    // Copy constructor (direct)
    cout << "\nCopy constructor test:" << endl;
    BST<int> tree3(tree);
    cout << "  Copy-constructed InOrder: ";
    tree3.InOrder();
    cout << endl;

    return 0;
}
