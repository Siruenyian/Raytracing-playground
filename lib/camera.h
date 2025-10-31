#if !defined(CAMERA)
#define CAMERA

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "hittable.h"
#include "material.h"

#include <iostream>
#include <vector>
class camera
{
private:
    vec3 camera_center;
    vec3 pixel100loc;
    vec3 pixel_delta_u;
    vec3 pixel_delta_v;
    double pixel_sample_scale;

    // camera basis vector
    vec3 u;
    vec3 v;
    vec3 w;

    // focus radius
    vec3 defocus_disk_u;
    vec3 defocus_disk_v;

    void init()
    {
        image_height = int(image_width / aspect_ratio);
        image_height = (image_height < 1) ? 1 : image_height;

        camera_center = lookfrom;

        // the focal length is essentially just the length of the target and camera center
        // auto focal_length = (lookfrom - lookat).length();

        auto theta = degrees_to_radians(vfov);
        auto h = std::tan(theta / 2);

        auto viewport_height = 2 * h * focus_distance;
        auto viewport_width = viewport_height * double(image_width) / image_height;

        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);
        // 2 direction vectors for each axis
        auto viewport_u = viewport_width * u;
        auto viewport_v = -viewport_height * -v;
        // spacing between pixels
        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;
        // this is for anti aliasing, controls the averaging of the pixels, the ower the worse the image is
        pixel_sample_scale = 1.0 / samples_per_pixel;
        // get upper leftmost corner
        auto viewport_upper_left = camera_center - (w * focus_distance) - viewport_u / 2 - viewport_v / 2;
        // location of the leftmost corner pixel
        pixel100loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        auto defocus_radius = focus_distance * std::tan(degrees_to_radians(defocus_angle / 2));
        defocus_disk_u = u * defocus_radius;
        defocus_disk_v = v * defocus_radius;
    }

    color ray_color(const ray &r, int depth, const hittable &world) const
    {
        // RECURSION BASE CASE
        if (depth <= 0)
        {
            return color(0, 0, 0);
        }

        hit_record rec;
        // check for a hit
        if (world.hit(r, interval(0.001, infinity), rec))
        {
            ray scattered;
            color attenuation;
            // if it hits, scatter the ray, this is how light behaves
            if (rec.mat->scatter(r, rec, attenuation, scattered))
            {
                // bounce2
                return attenuation * ray_color(scattered, depth - 1, world);
            }
            // if it doesnt hit anything
            return color(0, 0, 0);

            // vec3 direction = rec.normal + random_unit_vector();
            // return 0.5 * ray_color(ray(rec.p, direction), depth - 1, world);
        }
        // sky color
        vec3 unit_dir = unit_vector(r.direction());
        auto a = 0.5 * (unit_dir.y() + 1.0);
        return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.4, 0.4, 1.0);
    }
    // essentially randomizes sample position in a random point
    vec3 sample_square() const
    {
        // Returns the vector to a random point in the [-.5,-.5]-[+.5,+.5] unit square.
        return vec3(random_double() - 0.5, random_double() - 0.5, 0);
    }
    ray get_ray(int i, int j) const
    {
        // sample a random point in a pixel
        auto offset = sample_square();
        // shift the sampling by the random offset, creating anti aliasing
        auto pixel_Sample = pixel100loc + (pixel_delta_u * (i + offset.x())) + (pixel_delta_v * (j + offset.y()));
        // choose, if the defocus angle is 0/no focus just go with camera center, if not sample
        auto ray_origin = defocus_angle <= 0 ? camera_center : defocus_disk_sample();
        // get tray vec
        auto ray_dir = pixel_Sample - ray_origin;
        // std::cout << ray_dir;
        // return the actual ray
        return ray(ray_origin, ray_dir);
    }
    vec3 defocus_disk_sample() const
    {
        vec3 p = random_in_unit_disk();
        return camera_center + ((p[0] * defocus_disk_u) + (p[1] * defocus_disk_v));
    }

public:
    double aspect_ratio = 1.0;
    int image_width = 100;
    int image_height = 100;

    int samples_per_pixel = 10;
    int max_bounce = 10;

    double vfov = 60;

    double defocus_angle = 0;
    double focus_distance = 10;

    vec3 lookfrom = vec3(0, 0, 0);
    vec3 lookat = vec3(0, 0, -1);
    vec3 vup = vec3(0, -1, 0);

    void render(const std::string &location, hittable &world)
    {
        init();
        std::vector<unsigned char>
            pixels(image_width * image_height * 3);

        for (int y = 0; y < image_height; y++)
        {
            std::clog << "\rScanlines remaining: " << (image_height - y) << ' ' << std::flush;
            for (int x = 0; x < image_width; x++)
            {
                // auto pixel_center = pixel100loc + (x * pixel_delta_u) + (y * pixel_delta_v);
                // auto ray_direction = pixel_center - camera_center;
                // ray r(camera_center, ray_direction);
                // color pixel_color = ray_color(r, world);
                color pixel_color(0, 0, 0);
                for (int i = 0; i < samples_per_pixel; i++)
                {
                    ray r = get_ray(x, y);
                    // shoot and accumulate multiple rays
                    pixel_color += ray_color(r, max_bounce, world);
                }

                vec3 final_color = calculate_color(pixel_color * pixel_sample_scale);
                int index = (y * image_width + x) * 3;
                pixels[index + 0] = final_color.x(); // R
                pixels[index + 1] = final_color.y(); // G
                pixels[index + 2] = final_color.z(); // B
                // pixels[index + 0] = (255.999 * pixel_color.x() * pixel_sample_scale); // R
                // pixels[index + 1] = (255.999 * pixel_color.y() * pixel_sample_scale); // G
                // pixels[index + 2] = (255.999 * pixel_color.z() * pixel_sample_scale); // B
            }
        }
        // Save as PNG
        stbi_write_png(location.c_str(), image_width, image_height, 3, pixels.data(), image_width * 3);
        std::clog << "\rDone.           \n"
                  << std::flush;
    }
};

#endif // CAMERA
