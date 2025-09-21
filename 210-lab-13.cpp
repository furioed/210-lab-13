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

const int SIZE = 50; // array size

int main() {
    vector<double> numbers; // declare vector to hold 50 numbers
    ifstream infile("fiftynumbers.txt");

    // Check if file opened successfully
    if (!infile) {
        cerr << "Error: could not open fiftynumbers.txt.\n";
        return 1;
    }

    // Read numbers from file into vector
    double value;
    for (int i = 0; i < SIZE; i++) {
        infile >> value;              // read next number
        numbers.push_back(value);     // dynamically add value to vector
    }
    infile.close(); // close file after reading

    // Display basic vector info
    cout << "Vector size: " << numbers.size() << endl;           // size() shows current number of elements
    cout << "Is empty? " << (numbers.empty() ? "Yes" : "No") << endl; // check if vector has any elements
    cout << "First element: " << numbers.front() << endl;       // access first element
    cout << "Last element: " << numbers.back() << endl;         // access last element

    // Demonstrates vector statistics: average
    double avg = accumulate(numbers.begin(), numbers.end(), 0.0) / SIZE; // sum all elements & divide by SIZE
    cout << "\nAverage value: " << avg << endl;

    // Demonstrates finding min and max values
    auto minIt = min_element(numbers.begin(), numbers.end()); // iterator pointing to min value
    auto maxIt = max_element(numbers.begin(), numbers.end()); // iterator pointing to max value
    cout << "Min value: " << *minIt << ", Max value: " << *maxIt << endl; // dereference iterators

    // Demonstrates sorting the vector
    sort(numbers.begin(), numbers.end()); // sort elements in ascending order
    cout << "\nValues after sorting: ";
    for (auto n : numbers) {
        cout << n << " "; // print each value
    }
    cout << "\n";

    // Demonstrates fill and swap
    vector<double> backup(SIZE, -1); // backup vector filled with -1
    numbers.swap(backup);            // swap contents with original vector

    // Display first elements after swap
    cout << "\nAfter swap:" << endl;
    cout << "Numbers first element: " << numbers.front() << endl; // should now be -1
    cout << "Backup first element: " << backup.front() << endl;   // original first value

    return 0;
}
