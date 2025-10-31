#if !defined(SPHERE_H)
#define SPHERE_H

#include "material.h"

class sphere : public hittable
{
private:
    vec3 center;
    double radius;
    std::shared_ptr<material> mat;

public:
    // constructor and init value
    sphere(const vec3 center, double radius, std::shared_ptr<material> mat) : center(center), radius(std::fmax(0, radius)), mat(mat) {};
    bool hit(const ray &r, interval ray_t, hit_record &rec) const override
    {
        // get from center to ray origin
        vec3 oc = center - r.origin();
        // sphere in vector form is (C-P).(C-P)=r^2
        // rewriting everything and plugging in the quadratic formula gives the following
        // a h and c, in which b=-2h, plug it in then you get this to get rid of the -2(sphere only)
        // direction len of ray squared
        auto a = r.direction().length_squared();
        auto h = dot(r.direction(), oc);
        auto c = oc.length_squared() - radius * radius;
        // the bkuadrat-4ac thing to get a  sphere intersection
        // no discriminant means there are no real roots
        auto discriminant = h * h - a * c;

        // if ray doesnt hit, the discriminant is 0
        if (discriminant < 0)
        {
            return false;
        }

        auto discriminant_sqrt = std::sqrt(discriminant);
        //  we obtain two possible root, positive and negative

        // find the nearest root(negative root)
        auto root = (h - discriminant_sqrt) / a;
        if (!ray_t.surrounds(root))
        {
            root = (h + discriminant_sqrt) / a;
            if (!ray_t.surrounds(root))
            {
                return false;
            }
        }
        // stores the time of the hit
        rec.t = root;
        // hit where
        rec.p = r.at(rec.t);
        // surface normal vec, already nromalized because its divided by the len raidus
        vec3 outward_normal = (rec.p - center) / radius;
        // std::cout << outward_normal;
        // flip normal if the ray hits the inside of the sphere
        rec.set_face_normal(r, outward_normal);
        // set the sphere material when hit
        rec.mat = mat;
        return true;
    }
};

#endif // SPHERE_H
