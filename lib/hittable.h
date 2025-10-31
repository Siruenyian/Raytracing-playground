#if !defined(OBJECT_H)
#define OBJECT_H
#include "ray.h"
#include "interval.h"

class material;

class hit_record
{
public:
    vec3 p;
    vec3 normal;
    // we use pointer to a base calss materail* ,shared ptr used for memory sharing
    std::shared_ptr<material> mat;
    double t;
    bool front_face;
    // if dot is - it means the ray hits outside the surface
    // if dot is + it means the ray hits inside-we need to flip so its still the opposite of ray
    void set_face_normal(
        const ray &r, vec3 &outward_normal)
    {
        front_face = dot(r.direction(), outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

class hittable
{
public:
    virtual ~hittable() = default;
    virtual bool hit(const ray &r, interval ray_t, hit_record &rec) const = 0;
};

#endif // OBJECT_H
