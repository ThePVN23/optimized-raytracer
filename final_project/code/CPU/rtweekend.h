#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>

// c++ standard smart pointer aliases
using std::make_shared;
using std::shared_ptr;

// defines positive infinity used throughout the renderer
const double infinity = std::numeric_limits<double>::infinity();

// mathematical constant pi
const double pi = 3.1415926535897932385;

// converts degrees to radians
inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

// generates a random double in [0,1)
inline double random_double() {
    return std::rand() / (RAND_MAX + 1.0);
}

// generates a random double in [min,max)
inline double random_double(double min, double max) {
    return min + (max-min)*random_double();
}

// common project headers
#include "color.h"
#include "interval.h"
#include "ray.h"
#include "vec3.h"

#endif