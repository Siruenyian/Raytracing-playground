
#include "lib/utils.h"
#include "lib/color.h"
#include "lib/ray.h"
#include "lib/hittable.h"
#include "lib/hittable_list.h"
#include <vector>
#include <iostream>
#include "lib/sphere.h"
#include "lib/camera.h"

int main(int argc, char const *argv[])
{
    // hittable list
    hittable_list world;

    auto material_ground = make_shared<lambertian>(color(0.4, 0.4, 0.4));
    auto material_sphere_metal_1 = make_shared<metal>(color(1.0, 0.6, 0.2), 0.3);

    // since it accepts the reflection index we just write down, in this case from air to water
    auto material_sphere_dieletric = make_shared<dielectric>(1.0 / 1.3);

    // bubble material
    auto material_sphere_bubble_container = make_shared<dielectric>(1.50);
    auto material_sphere_bubble = make_shared<dielectric>(1.00 / 1.7);

    auto material_sphere_normal_1 = make_shared<lambertian>(color(0.1, 0.2, 0.5));

    world.add(make_shared<sphere>(point3(0, -100.5, -1), 100, material_ground));
    world.add(make_shared<sphere>(point3(0, 0, -1), 0.5, material_sphere_normal_1));
    world.add(make_shared<sphere>(point3(-1, 0, -1), 0.5, material_sphere_metal_1));

    world.add(make_shared<sphere>(point3(1, 0, -1), 0.5, material_sphere_bubble_container));
    world.add(make_shared<sphere>(point3(1, 0, -1), 0.48, material_sphere_bubble));

    // camera object
    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 400;
    // max light bounce
    cam.max_bounce = 20;
    // increase this for better sample clarity
    cam.samples_per_pixel = 100;

    cam.vfov = 30;
    cam.lookat = vec3(0, 0, -1);
    cam.lookfrom = vec3(2.7, 0, -2.5);

    cam.defocus_angle = 2.0;
    cam.focus_distance = 3.2;

    cam.render("render.png", world);
}
