/*
 * Sin-Yaw Wang <swang24@scu.edu>
 * CSEN 79 Lab7 STL Algorithms
 * 
 * The Record Class
 * The BMI comparitor function and the class for the functor comparito should be friends to this class.
 */
#ifndef RECORD_H
#define RECORD_H
namespace csen79 {

class Record {
public:
    static constexpr int EpochYear = 1900;
    const float getBMI() const { return weight / height / height * 703;}

    Record();
    Record(const std::string& f, const std::string& l);
    
    // comparison operators to be declare here

    // RHS int value is 1-based month (e.g. 3 == March)
    bool operator==(int month1based) const { return (birth.tm_mon + 1) == month1based; }

    bool operator<(const Record& rh) const;
private:
    std::string first;
    std::string last;
    std::tm birth; // tm_year: years since 1900, tm_month: 0-11
    float weight; // lbs
    int height; // in

friend std::istream &operator>>(std::istream &, Record &);
friend std::ostream &operator<<(std::ostream &, const Record &);

// Examples of friending the function and functor class
// friend const bool BMIless(const Record &lh, const Record &rh);
// friend class HeightLess;
};

}
#endif // RECORD_H