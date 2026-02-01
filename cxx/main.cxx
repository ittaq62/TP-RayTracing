#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <omp.h>

#include "rtweekend.hxx"

#include "color.hxx"
#include "hittable.hxx"
#include "hittable_list.hxx"
#include "interval.hxx"
#include "sphere.hxx"
#include "triangle.hxx"

// Fonction récursive avec rebonds diffus
color ray_color(const ray &r, int depth, const hittable& world)
{
    if (depth <= 0)
        return color(0, 0, 0);

    hit_record rec;
    if (world.hit(r, interval(0.001, infinity), rec)) {
        vec3 direction = rec.normal + random_unit_vector();
        return 0.5 * ray_color(ray(rec.p, direction), depth - 1, world);
    }

    vec3 unit_direction = unit_vector(r.direction());
    auto a = 0.5*(unit_direction.y() + 1.0);
    return (1.0-a)*color(1.0, 1.0, 1.0) + a*color(0.5, 0.7, 1.0);
}

int main()
{
    // Image
    auto aspect_ratio = 16.0 / 9.0;
    int image_width = 400;
    int samples_per_pixel = 50;
    int max_depth = 10;

    int image_height = static_cast<int>(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    // World
    hittable_list world;
    world.add(make_shared<sphere>(point3(0, 0, -1), 0.5));
    world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));

    // Camera
    auto focal_length = 1.0;
    auto viewport_height = 2.0;
    auto viewport_width = viewport_height * (static_cast<double>(image_width)/image_height);
    auto camera_center = point3(0, 0, 0);

    auto viewport_u = vec3(viewport_width, 0, 0);
    auto viewport_v = vec3(0, -viewport_height, 0);

    auto pixel_delta_u = viewport_u / image_width;
    auto pixel_delta_v = viewport_v / image_height;

    auto viewport_upper_left = camera_center
                             - vec3(0, 0, focal_length) - viewport_u/2 - viewport_v/2;
    auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

    // Stocker les pixels dans un tableau (nécessaire pour la parallélisation)
    std::vector<color> image(image_width * image_height);

    // Render parallélisé
    #pragma omp parallel for schedule(dynamic)
    for (int j = 0; j < image_height; ++j)
    {
        for (int i = 0; i < image_width; ++i)
        {
            color pixel_color(0, 0, 0);

            for (int sample = 0; sample < samples_per_pixel; ++sample)
            {
                auto offset_u = random_double() - 0.5;
                auto offset_v = random_double() - 0.5;

                auto pixel_center = pixel00_loc 
                                  + ((i + offset_u) * pixel_delta_u) 
                                  + ((j + offset_v) * pixel_delta_v);
                auto ray_direction = pixel_center - camera_center;
                ray r(camera_center, ray_direction);

                pixel_color = pixel_color + ray_color(r, max_depth, world);
            }

            pixel_color = pixel_color * (1.0 / samples_per_pixel);
            image[j * image_width + i] = pixel_color;
        }
    }

    // Écriture de l'image
    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
    for (int j = 0; j < image_height; ++j)
    {
        for (int i = 0; i < image_width; ++i)
        {
            write_color(std::cout, image[j * image_width + i]);
        }
    }

    std::clog << "Done.\n";
}
