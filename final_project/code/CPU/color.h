#ifndef COLOR_H
#define COLOR_H

#include "interval.h"
#include "vec3.h"

using color = vec3;

// converts linear color values to gamma-corrected values
inline double linear_to_gamma(double linear_component)
{
    if (linear_component > 0)
        return std::sqrt(linear_component);

    return 0;
}

// helper: convert a gamma‑corrected component to a 0‑255 byte value
inline int gamma_component_to_byte(double component) {
    static const interval intensity(0.000, 0.999);
    return int(256 * intensity.clamp(component));
}

// writes a color value to the output stream
void write_color(std::ostream& out, const color& pixel_color) {
    // extract and gamma‑correct components
    double r = linear_to_gamma(pixel_color.x());
    double g = linear_to_gamma(pixel_color.y());
    double b = linear_to_gamma(pixel_color.z());

    // convert to final byte values
    int rbyte = gamma_component_to_byte(r);
    int gbyte = gamma_component_to_byte(g);
    int bbyte = gamma_component_to_byte(b);

    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif