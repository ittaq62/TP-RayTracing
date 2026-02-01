#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "rtweekend.hxx"

#include "color.hxx"
#include "hittable.hxx"
#include "hittable_list.hxx"
#include "interval.hxx"
#include "sphere.hxx"
#include "triangle.hxx"

// Fonction pour charger un fichier PLY
void charger_ply(const std::string& path, std::vector<point3>& sommets, std::vector<std::vector<int>>& faces) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Erreur: impossible d'ouvrir " << path << std::endl;
        return;
    }

    std::string line;
    int nb_sommets = 0;
    int nb_faces = 0;

    while (std::getline(file, line)) {
        if (line.find("element vertex") != std::string::npos) {
            std::istringstream iss(line);
            std::string tmp1, tmp2;
            iss >> tmp1 >> tmp2 >> nb_sommets;
        }
        else if (line.find("element face") != std::string::npos) {
            std::istringstream iss(line);
            std::string tmp1, tmp2;
            iss >> tmp1 >> tmp2 >> nb_faces;
        }
        else if (line == "end_header") {
            break;
        }
    }

    for (int i = 0; i < nb_sommets; ++i) {
        std::getline(file, line);
        std::istringstream iss(line);
        double x, y, z;
        iss >> x >> y >> z;
        sommets.push_back(point3(x, y, z));
    }

    for (int i = 0; i < nb_faces; ++i) {
        std::getline(file, line);
        std::istringstream iss(line);
        int n, s1, s2, s3;
        iss >> n >> s1 >> s2 >> s3;
        faces.push_back({s1, s2, s3});
    }

    file.close();
}

color ray_color(const ray &r, const hittable& world)
{
    hit_record rec;
    if (world.hit(r, interval(0, infinity), rec)) {
        return 0.5 * (rec.normal + color(1,1,1));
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
    int samples_per_pixel = 10;  // Nombre de rayons par pixel pour l'antialiasing

    int image_height = static_cast<int>(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    // World - deux sphères pour tester l'antialiasing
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

    // Render
    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; ++j)
    {
        std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
        for (int i = 0; i < image_width; ++i)
        {
            color pixel_color(0, 0, 0);

            // Envoyer plusieurs rayons par pixel (antialiasing)
            for (int sample = 0; sample < samples_per_pixel; ++sample)
            {
                // Décalage aléatoire dans le pixel
                auto offset_u = random_double() - 0.5;
                auto offset_v = random_double() - 0.5;

                auto pixel_center = pixel00_loc 
                                  + ((i + offset_u) * pixel_delta_u) 
                                  + ((j + offset_v) * pixel_delta_v);
                auto ray_direction = pixel_center - camera_center;
                ray r(camera_center, ray_direction);

                pixel_color = pixel_color + ray_color(r, world);
            }

            // Moyenne des couleurs
            pixel_color = pixel_color * (1.0 / samples_per_pixel);
            write_color(std::cout, pixel_color);
        }
    }

    std::clog << "\rDone.                 \n";
}
