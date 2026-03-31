/**
 * @file main.cpp
 * @brief Lab 7 Exercise 2 - STL map: student ID to student name
 * @author Dhruv Goswami (35373785)
 * @date March 2026
 *
 * Demonstrates std::map operations: insert, find, iterate, erase, size.
 * Map stores entries ordered by key and enforces unique keys.
 *
 * Changes from previous lab work:
 * - Replaced manual data structures with std::map
 * - No need to implement search/sort ourselves; map handles ordering
 * - Insertion, lookup, and deletion are all O(log n) via the balanced tree
 * - Key uniqueness is enforced automatically by the container
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>

using std::cout;
using std::endl;
using std::string;
using std::map;
using std::ifstream;
using std::istringstream;

/**
 * @brief Print all entries in the map.
 * @param students The map to print.
 */
void PrintAll(const map<int, string>& students)
{
    cout << "--- All students (ordered by ID) ---" << endl;
    for (map<int, string>::const_iterator it = students.begin();
         it != students.end(); ++it)
    {
        cout << "  " << it->first << " : " << it->second << endl;
    }
    cout << "Total: " << students.size() << endl;
    cout << endl;
}

int main()
{
    map<int, string> students;

    // 1. Read student data from file
    cout << "=== Loading students from file ===" << endl;
    ifstream inFile("students.txt");
    if (!inFile)
    {
        cout << "Error: could not open students.txt" << endl;
        return 1;
    }

    string line;
    while (std::getline(inFile, line))
    {
        if (line.empty())
            continue;

        istringstream ss(line);
        string idStr, name;
        std::getline(ss, idStr, ',');
        std::getline(ss, name);

        int id = std::atoi(idStr.c_str());
        students[id] = name;
        cout << "  Loaded: " << id << " -> " << name << endl;
    }
    inFile.close();
    cout << endl;

    // 2. Print all entries (demonstrates iteration and ordered keys)
    PrintAll(students);

    // 3. Search using find
    cout << "=== Search (find) ===" << endl;
    int searchId = 35373785;
    map<int, string>::iterator it = students.find(searchId);
    if (it != students.end())
        cout << "  Found " << searchId << " : " << it->second << endl;
    else
        cout << "  " << searchId << " not found" << endl;

    searchId = 11111111;
    it = students.find(searchId);
    if (it != students.end())
        cout << "  Found " << searchId << " : " << it->second << endl;
    else
        cout << "  " << searchId << " not found" << endl;
    cout << endl;

    // 4. Insert a new student
    cout << "=== Insert ===" << endl;
    students[77778888] = "Alice Brown";
    cout << "  Inserted 77778888 -> Alice Brown" << endl;
    cout << "  Size after insert: " << students.size() << endl;
    cout << endl;

    // 5. Demonstrate unique keys (overwrite existing)
    cout << "=== Unique keys (overwrite) ===" << endl;
    cout << "  Before: 12345678 -> " << students[12345678] << endl;
    students[12345678] = "John Smith Jr";
    cout << "  After:  12345678 -> " << students[12345678] << endl;
    cout << endl;

    // 6. Erase a student
    cout << "=== Erase ===" << endl;
    cout << "  Size before erase: " << students.size() << endl;
    students.erase(99887766);
    cout << "  Erased 99887766 (Jane Doe)" << endl;
    cout << "  Size after erase: " << students.size() << endl;
    cout << endl;

    // 7. Final state
    PrintAll(students);

    return 0;
}
