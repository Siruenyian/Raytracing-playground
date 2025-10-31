#if !defined(UTILS)
#define UTILS
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <random>

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// convert degrees to radians
inline double degrees_to_radians(double degrees)
{
    return degrees * pi / 180.0;
}

// returns random doubles
inline double random_double()
{
    return std::rand() / (RAND_MAX + 1.0);
}
inline double random_double(double min, double max)
{
    return min + (max - min) * random_double();
}
// convert and normalizes linear size to gamma space
inline double linear_to_gamma(double linear_component)
{
    if (linear_component > 0)
        return std::sqrt(linear_component);

    return 0;
}

#endif // UTILS
