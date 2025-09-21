// COMSC-210 | Lab 13 | Mamadou Sissoko
// IDE used: Visual Studio Code
//
// Demonstrates basic std::vector member functions: size, empty, front, back, push_back, sort, min/max, and swap.
// Converted from Lab 12 array code

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

const int SIZE = 50; // expected number of numbers to read

int main() {
    vector<double> numbers; // vector to store numbers
    ifstream infile("fiftynumbers.txt");

    // Check if file opened successfully
    if (!infile) {
        cerr << "Error: could not open fiftynumbers.txt. Make sure the file exists in the program directory.\n";
        return 1;
    }

    // Read numbers from file into vector with input validation
    double value;
    int count = 0; // counter to track number of numbers read
    while (infile >> value && count < SIZE) {
        numbers.push_back(value); // dynamically adds value to vector, automatically resizing
        count++;                  // increment count of numbers read
    }
    infile.close(); // close file after reading

    // Warn user if fewer numbers were read
    if (numbers.size() < SIZE) {
        cerr << "Warning: expected " << SIZE << " numbers but read only " << numbers.size() << ".\n";
        cerr << "Check the input file for missing or invalid data.\n";
    }

    // Display basic vector information
    cout << "Vector size: " << numbers.size() << endl;           // size() shows current number of elements
    cout << "Is empty? " << (numbers.empty() ? "Yes" : "No") << endl; // check if vector has any elements

    if (!numbers.empty()) { // only display if vector has elements
        cout << "First element: " << numbers.front() << endl;   // access first element
        cout << "Last element: " << numbers.back() << endl;     // access last element
    }

    // Demonstrates vector statistics: average
    double avg = numbers.empty() ? 0.0 : accumulate(numbers.begin(), numbers.end(), 0.0) / numbers.size();
    cout << "\nAverage value: " << avg << endl;                 // calculate sum using accumulate, divide by size

    // Demonstrates finding min and max values
    if (!numbers.empty()) {
        auto minIt = min_element(numbers.begin(), numbers.end()); // iterator pointing to min value
        auto maxIt = max_element(numbers.begin(), numbers.end()); // iterator pointing to max value
        cout << "Min value: " << *minIt << ", Max value: " << *maxIt << endl; // dereference iterators
    }

    // Demonstrates sorting the vector
    if (!numbers.empty()) {
        sort(numbers.begin(), numbers.end()); // sort elements in ascending order
        cout << "\nValues after sorting: ";
        for (auto n : numbers) {
            cout << n << " "; // print each value
        }
        cout << "\n";
    }

    // Demonstrates fill and swap
    vector<double> backup(SIZE, -1); // backup vector filled with -1
    numbers.swap(backup);            // swap contents with original vector
    cout << "\nAfter swap:" << endl;
    if (!numbers.empty()) cout << "Numbers first element: " << numbers.front() << endl; // should now be -1
    cout << "Backup first element: " << backup.front() << endl;   // original first value

    return 0;
}
