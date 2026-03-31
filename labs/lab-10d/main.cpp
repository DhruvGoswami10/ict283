// main.cpp - Lab 10 Exercise d: Template BST with function pointers
// Tests all BST operations including pass by value, const reference,
// and reference. Demonstrates function pointer callbacks.
//
// author Dhruv Goswami
// student ID 35373785

#include <iostream>
#include <fstream>
#include "BST.h"
#include "Date.h"

using namespace std;

// --- Function pointer callbacks for int BST ---

void PrintInt(const int& value)
{
    cout << value << " ";
}

// --- Function pointer callbacks for Date BST ---

void PrintDate(const Date& d)
{
    cout << d << " ";
}

// --- Pass-by tests for int BST ---

// Pass by value: copy constructor is invoked, original unaffected
void TestIntByValue(BST<int> treeCopy)
{
    cout << "  [By value] InOrder: ";
    treeCopy.InOrder(PrintInt);
    cout << endl;

    treeCopy.Insert(999);
    cout << "  Inserted 999 into copy. Search 999 in copy: "
         << (treeCopy.Search(999) ? "Found" : "Not found") << endl;
    cout << "  Invariant holds: " << (treeCopy.CheckInvariant() ? "Yes" : "No") << endl;
}

// Pass by const reference: read-only access, no copy
void TestIntByConstRef(const BST<int>& treeRef)
{
    cout << "  [By const ref] InOrder: ";
    treeRef.InOrder(PrintInt);
    cout << endl;
    cout << "  Invariant holds: " << (treeRef.CheckInvariant() ? "Yes" : "No") << endl;
}

// Pass by reference: modifications propagate back to caller
void TestIntByRef(BST<int>& treeRef)
{
    cout << "  [By ref] InOrder: ";
    treeRef.InOrder(PrintInt);
    cout << endl;

    treeRef.Insert(888);
    cout << "  Inserted 888 via reference." << endl;
}

// --- Pass-by tests for Date BST ---

void TestDateByValue(BST<Date> treeCopy)
{
    cout << "  [By value] InOrder: ";
    treeCopy.InOrder(PrintDate);
    cout << endl;
    cout << "  Invariant holds: " << (treeCopy.CheckInvariant() ? "Yes" : "No") << endl;
}

void TestDateByConstRef(const BST<Date>& treeRef)
{
    cout << "  [By const ref] InOrder: ";
    treeRef.InOrder(PrintDate);
    cout << endl;
    cout << "  Invariant holds: " << (treeRef.CheckInvariant() ? "Yes" : "No") << endl;
}

void TestDateByRef(BST<Date>& treeRef)
{
    cout << "  [By ref] InOrder: ";
    treeRef.InOrder(PrintDate);
    cout << endl;
}

// ============ Main ============

int main()
{
    // ========== PART 1: Integer BST ==========
    cout << "===== PART 1: BST<int> with function pointers =====" << endl;

    BST<int> intTree;

    cout << "Empty tree: IsEmpty = " << (intTree.IsEmpty() ? "Yes" : "No") << endl;

    ifstream infile("int_data.txt");
    if (!infile)
    {
        cout << "Error: could not open int_data.txt" << endl;
        return 1;
    }

    int val;
    cout << "Inserting: ";
    while (infile >> val)
    {
        cout << val << " ";
        intTree.Insert(val);
    }
    infile.close();
    cout << endl;

    cout << "After insert: IsEmpty = " << (intTree.IsEmpty() ? "Yes" : "No") << endl;
    cout << "Invariant holds: " << (intTree.CheckInvariant() ? "Yes" : "No") << endl;

    // All three traversals using function pointers
    cout << "\nInOrder:   ";
    intTree.InOrder(PrintInt);
    cout << endl;

    cout << "PreOrder:  ";
    intTree.PreOrder(PrintInt);
    cout << endl;

    cout << "PostOrder: ";
    intTree.PostOrder(PrintInt);
    cout << endl;

    // Search
    cout << "\nSearch tests:" << endl;
    int searches[] = {50, 20, 75, 99, 10};
    for (int i = 0; i < 5; i++)
    {
        cout << "  Search " << searches[i] << ": "
             << (intTree.Search(searches[i]) ? "Found" : "Not found") << endl;
    }

    // Pass by value (copy ctor fires, original unchanged)
    cout << "\nPass by VALUE test:" << endl;
    TestIntByValue(intTree);
    cout << "  After return - search 999 in original: "
         << (intTree.Search(999) ? "Found" : "Not found")
         << " (should be Not found)" << endl;

    // Pass by const reference
    cout << "\nPass by CONST REFERENCE test:" << endl;
    TestIntByConstRef(intTree);

    // Pass by reference (modifications affect caller)
    cout << "\nPass by REFERENCE test:" << endl;
    TestIntByRef(intTree);
    cout << "  After return - search 888 in original: "
         << (intTree.Search(888) ? "Found" : "Not found")
         << " (should be Found)" << endl;

    // Assignment operator
    cout << "\nAssignment operator test:" << endl;
    BST<int> intTree2;
    intTree2 = intTree;
    cout << "  Assigned tree InOrder: ";
    intTree2.InOrder(PrintInt);
    cout << endl;
    cout << "  Assigned tree invariant: "
         << (intTree2.CheckInvariant() ? "Yes" : "No") << endl;

    intTree2.Insert(777);
    cout << "  Search 777 in copy: "
         << (intTree2.Search(777) ? "Found" : "Not found") << endl;
    cout << "  Search 777 in original: "
         << (intTree.Search(777) ? "Found" : "Not found")
         << " (should be Not found)" << endl;

    // Copy constructor (direct)
    cout << "\nCopy constructor test:" << endl;
    BST<int> intTree3(intTree);
    cout << "  Copy-constructed InOrder: ";
    intTree3.InOrder(PrintInt);
    cout << endl;
    cout << "  Copy invariant: "
         << (intTree3.CheckInvariant() ? "Yes" : "No") << endl;

    // ========== PART 2: Date BST ==========
    cout << "\n===== PART 2: BST<Date> with function pointers =====" << endl;

    BST<Date> dateTree;

    ifstream datefile("date.txt");
    if (!datefile)
    {
        cout << "Error: could not open date.txt" << endl;
        return 1;
    }

    int dd, mm, yy;
    cout << "Inserting dates: ";
    while (datefile >> dd >> mm >> yy)
    {
        Date d(dd, mm, yy);
        cout << d << "  ";
        dateTree.Insert(d);
    }
    datefile.close();
    cout << endl;

    cout << "Invariant holds: " << (dateTree.CheckInvariant() ? "Yes" : "No") << endl;

    cout << "\nInOrder:   ";
    dateTree.InOrder(PrintDate);
    cout << endl;

    cout << "PreOrder:  ";
    dateTree.PreOrder(PrintDate);
    cout << endl;

    cout << "PostOrder: ";
    dateTree.PostOrder(PrintDate);
    cout << endl;

    // Search
    cout << "\nSearch tests:" << endl;
    Date s1(15, 3, 2015);
    Date s2(1, 1, 2025);
    cout << "  Search " << s1 << ": "
         << (dateTree.Search(s1) ? "Found" : "Not found") << endl;
    cout << "  Search " << s2 << ": "
         << (dateTree.Search(s2) ? "Found" : "Not found") << endl;

    cout << "\nPass by VALUE:" << endl;
    TestDateByValue(dateTree);

    cout << "\nPass by CONST REF:" << endl;
    TestDateByConstRef(dateTree);

    cout << "\nPass by REF:" << endl;
    TestDateByRef(dateTree);

    cout << "\nAssignment operator:" << endl;
    BST<Date> dateTree2;
    dateTree2 = dateTree;
    cout << "  Assigned tree InOrder: ";
    dateTree2.InOrder(PrintDate);
    cout << endl;
    cout << "  Invariant: " << (dateTree2.CheckInvariant() ? "Yes" : "No") << endl;

    cout << "\nAll tests complete." << endl;

    return 0;
}
