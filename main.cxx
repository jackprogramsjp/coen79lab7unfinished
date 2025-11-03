/*
 * Sin-Yaw Wang <swang24@scu.edu>
 * CSEN 79 Lab7 STL Algorithms
 */
#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include "record.h"

namespace csen79 {

// Here you declare/define BMI comparitor and the class for the functor

    // BMI functor (no friendship needed because getBMI() is public)
    struct CompareByBMI {
        bool operator()(const Record& a, const Record& b) const {
            return a.getBMI() < b.getBMI();
        }
    };

}

using namespace std;
using namespace csen79;

int main(void) {

    // read in all lines from stdin.
    // run with stdin redirection
    // Otherwise, open a file and replace cin with a ifstream
    string line;
    vector<Record> records;
    while (getline(cin, line)) {
        std::stringstream sio(line);
        Record r;
        if (sio >> r)
            records.push_back(r);
    }

    // Your code for the assignment here

    // List everyone born in March using std::find, which uses our Record==int month operator
    cout << "Born in March:\n";
    int march = 3;
    auto it = std::find(records.begin(), records.end(), march);
    // Returns an iterator to the first element in the range [first, last) that satisfices specific criteria
    // (or last if there is no such iterator)
    int count = 0;
    while (it != records.end()) {
        cout << *it << "\n";
        ++count;
        // std::next(it) returns new iterator, leaves original unchanged
        // the point of next is because STL algos are generic, so some iterators don't support it + 1
        it = std::find(std::next(it), records.end(), march);
    }
    cout << "Total born in March: " << count << "\n\n";

    // Sort alphabetically by last name (then first) using operator<
    // Internally calls operator<
    // lhs < rhs:
    //  if true then keep lhs before rhs
    //  if false then swap them if needed
    std::sort(records.begin(), records.end());

    // Show a small preview after sorting last names
    cout << "First existing 10 after sorting last names:\n";
    for (size_t i = 0; i < std::min<size_t>(10, records.size()); ++i)
        cout << records[i] << "\n";
    cout << "\n";

    //binary_search for "Lily Liu"
    Record target("Lily", "Liu");
    // Because sorted, it can be used for binary search:
    // 1. Middle check
    //  Compare target vs records[mid] using operator<
    // 2. Comparison result
    //   If target == records[mid], found it → return true.
    //   If target < records[mid], search the left half.
    //   If target > records[mid], search the right half.
    // 3. Repeat
    //   It keeps halving the range until either it finds the element or the search range becomes empty.
    bool exists = std::binary_search(records.begin(), records.end(), target);
    cout << "Lily Liu existence: " << (exists ? "yes" : "no") << "\n\n";

    // Sort by BMI (ascending) using a functor
    // Put a before b if their BMI is smaller
    std::sort(records.begin(), records.end(), CompareByBMI());

    cout << "Lowest 10 BMI:\n";
    for (size_t i = 0; i < std::min<size_t>(10, records.size()); ++i) {
        cout << records[i] << "  BMI=" << records[i].getBMI() << "\n";
    }

    // Lower bound:
    // Returns an iterator to the first element that is greater than or equal to the target.
    // gives the start of a block of equal values.

    // Upper bound:
    // Returns an iterator to the first element that is strictly greater than the target.
    // gives the end of that block.

    return EXIT_SUCCESS;
}