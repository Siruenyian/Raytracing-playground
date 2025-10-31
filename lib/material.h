#if !defined(MATERIAH_H)
#define MATERIAH_H

#include "ray.h"
#include "color.h"
// #include "hittable.h"

using std::shared_ptr;

class material
{
public:
    virtual ~material() = default;
    virtual bool scatter(
        const ray &r_in, const hit_record &rec, color &attenuation, ray &scattered) const
    {
        return false;
    }
};

// defines lambertian/diffuse reflection
class lambertian : public material
{
private:
    color albedo;

public:
    lambertian(const color &albedo) : albedo(albedo) {};
    bool scatter(const ray &r_in, const hit_record &rec, color &attenuation, ray &scattered)
        const override
    {
        // sometimes lamberitan can always scatter or just attenuate light
        // or hear me out, we can scatter with the probability albedo/p
        auto scatter_direction = rec.normal + random_unit_vector();
        if (scatter_direction.near_zero())
        {
            /* code */
            scatter_direction = rec.normal;
        }

        scattered = ray(rec.p, scatter_direction);
        attenuation = albedo;
        return true;
    }
};

class metal : public material
{
private:
    color albedo;
    double fuzz;

public:
    metal(const color &albedo, double fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {};
    bool scatter(const ray &r_in, const hit_record &rec, color &attenuation, ray &scattered)
        const override
    {
        // full reflection
        vec3 reflected = reflect(r_in.direction(), rec.normal);
        // full reflected ray+fuzziness of a random vector
        reflected = unit_vector(reflected) + (fuzz * random_unit_vector());
        scattered = ray(rec.p, reflected);
        attenuation = albedo;

        return dot(scattered.direction(), rec.normal) > 0;
    }
};

class dielectric : public material
{
private:
    double refraction_index;
    static double reflectance(double cosine, double refraction_index)
    {
        // read this, I'm lazy
        // https://en.wikipedia.org/wiki/Schlick%27s_approximation
        // r0 = (1 - refraction_index) / (1 + refraction_index)
        // reflectance or r(theta) = r0 + (1 - r0) * (1 - cosine)^5
        auto r0 = (1 - refraction_index) / (1 + refraction_index);
        r0 = r0 * r0;
        return r0 + (1 - r0) * std::pow((1 - cosine), 5);
    }

public:
    dielectric(double refraction_index) : refraction_index(refraction_index) {};
    bool scatter(const ray &r_in, const hit_record &rec, color &attenuation, ray &scattered)
        const override
    {
        attenuation = color(1.0, 1.0, 1.0);
        double ri = rec.front_face ? (1.0 / refraction_index) : refraction_index;

        vec3 unit_direction = unit_vector(r_in.direction());

        double cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);
        // convert to sin using identity
        double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);
        vec3 direction;
        // calculate if the reflcetion index adn sin theta is bigger than 1
        // if it is some light must be reflected
        if (ri * sin_theta > 1.0 || reflectance(cos_theta, ri) > random_double())
        {
            direction = reflect(unit_direction, rec.normal);
        }
        else
        {
            direction = refract(unit_direction, rec.normal, ri);
        }

        scattered = ray(rec.p, direction);

        return true;
    }
};

#endif // MATERIAH_H
