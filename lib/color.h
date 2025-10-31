#ifndef COLOR_H
#define COLOR_H
#include "vector3.h"
#include <iostream>
#include "interval.h"

using color = vec3;

color calculate_color(const color &pixel_color)
{
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();
    // gamma correction
    r = linear_to_gamma(r);
    g = linear_to_gamma(g);
    b = linear_to_gamma(b);
    // translate 0,1 interval to 0,255
    static const interval intensity(0.000, 0.999);
    double rbyte = (255.999 * intensity.clamp(r));
    double gbyte = (255.999 * intensity.clamp(g));
    double bbyte = (255.999 * intensity.clamp(b));
    // std::cout << rbyte << " ";
    return color(rbyte, gbyte, bbyte);
}

#endif