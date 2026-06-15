#ifndef RAY_H
#define RAY_H

#include "vec3.h"

// represents a ray with origin and direction
class ray {
  public:
    // constructs an empty ray
    ray() {}

    // constructs a ray from origin and direction
    ray(const point3& origin, const vec3& direction) : orig(origin), dir(direction) {}

    // returns the ray origin point
    const point3& origin() const { return orig; }

    // returns the ray direction vector
    const vec3& direction() const { return dir; }

    // evaluates the ray position at parameter t
    point3 at(double t) const {
        return orig + t * dir;
    }

  private:
    point3 orig;   // ray origin
    vec3 dir;      // ray direction
};

#endif