#ifndef RAY_H
#define RAY_H
#include "vector3.h"
class ray
{
private:
    point3 orig;
    vec3 dir;

public:
    ray() {}
    ray(const point3 &origin, const point3 &direction) : orig(origin), dir(direction) {}
    const point3 &origin() const { return orig; }
    const point3 &direction() const { return dir; }
    point3 at(double t) const
    {
        //  a function of P(t)=A+tb
        // essentially returns a position of intersection at timestep t
        return orig + t * dir;
    }
};

#endif