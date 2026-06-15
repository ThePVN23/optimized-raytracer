#ifndef INTERVAL_H
#define INTERVAL_H

// represents a double-precision interval [min, max]
class interval {
  public:
    double min, max;

    // creates an empty interval
    interval() : min(+infinity), max(-infinity) {}

    // creates an interval with minimum and maximum values
    interval(double min, double max) : min(min), max(max) {}

    // returns the size of the interval
    double size() const {
        return max - min;
    }

    // checks if a value is inside the interval (inclusive)
    bool contains(double x) const {
        return min <= x && x <= max;
    }

    // checks if a value is strictly inside the interval (exclusive)
    bool surrounds(double x) const {
        return min < x && x < max;
    }

    // clamps a value to the interval range
    double clamp(double x) const {
        if (x < min) return min;
        if (x > max) return max;
        return x;
    }

    // predefined constant intervals
    static const interval empty, universe;
};

// empty interval: no real numbers
const interval interval::empty    = interval(+infinity, -infinity);
// universe interval: all real numbers
const interval interval::universe = interval(-infinity, +infinity);

#endif