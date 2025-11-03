/*
 * Sin-Yaw Wang <swang24@scu.edu>
 * CSEN 79 Lab7 STL Algorithms
 * 
 * In this file, we recommend, that you implement the operators and member
 * functions for class Records
 */
#include <iostream>
#include "record.h"

namespace csen79 {

    Record::Record() {
        first = std::string{};
        last = std::string{};
        birth = std::tm{};
        birth.tm_year = 0; // 1900
        birth.tm_mon = 0; // Jan (0-based inside tm)
        birth.tm_mday = 1;

        weight = 0.0f;
        height = 1;
    }


    Record::Record(const std::string &f, const std::string &l) {
        first = f;
        last = l;

        birth = std::tm{};
        birth.tm_year = 0; // 1900
        birth.tm_mon = 0; // Jan (0-based inside tm)
        birth.tm_mday = 1;

        weight = 0.0f;
        height = 1;
    }


    // Order by last name, then first name
    bool Record::operator<(const Record &rh) const {
        if (last != rh.last)   return last < rh.last;
        return first < rh.first;
    }

    // e.g.
    // 'a' (97) vs. 'b' (98), since 97 < 98, "apple" < "banana"//
    //
    // If one string is a prefix of another, shorter string comes first
    // "car" < "carb" = true
    // "car" > "ca" = true

}