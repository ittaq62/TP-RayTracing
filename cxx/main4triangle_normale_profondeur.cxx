#include <iostream>

#include "color.hxx"
#include "vec3.hxx"
#include "ray.hxx"

// Algorithme de Möller-Trumbore pour l'intersection rayon-triangle
// Retourne la valeur de t si intersection, -1.0 sinon
double hit_triangle(const point3& v0, const point3& v1, const point3& v2, const ray& r) {
    const double EPSILON = 0.0000001;
    
    vec3 edge1 = v1 - v0;
    vec3 edge2 = v2 - v0;
    
    vec3 h = cross(r.direction(), edge2);
    double a = dot(edge1, h);
    
    // Le rayon est parallèle au triangle
    if (a > -EPSILON && a < EPSILON)
        return -1.0;
    
    double f = 1.0 / a;
    vec3 s = r.origin() - v0;
    double u = f * dot(s, h);
    
    // Le point d'intersection est en dehors du triangle
    if (u < 0.0 || u > 1.0)
        return -1.0;
    
    vec3 q = cross(s, edge1);
    double v = f * dot(r.direction(), q);
    
    // Le point d'intersection est en dehors du triangle
    if (v < 0.0 || u + v > 1.0)
        return -1.0;
    
    double t = f * dot(edge2, q);
    
    // Intersection valide
    if (t > EPSILON)
        return t;
    else
        return -1.0;
}

// Calcule la normale d'un triangle (perpendiculaire à sa surface)
vec3 triangle_normal(const point3& v0, const point3& v1, const point3& v2) {
    vec3 edge1 = v1 - v0;
    vec3 edge2 = v2 - v0;
    return unit_vector(cross(edge1, edge2));
}

color ray_color(const ray& r) {
    // Triangle avec profondeur différente : v0 est plus loin
    point3 v0(0, 0, -1.3);
    point3 v1(0.6, 0, -1);
    point3 v2(0, 0.4, -1);
    
    if (hit_triangle(v0, v1, v2, r) > 0.0) {
        vec3 N = triangle_normal(v0, v1, v2);
        return 0.5 * color(N.x() + 1, N.y() + 1, N.z() + 1);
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

    // Calculate the image height, and ensure that it's at least 1.
    int image_height = static_cast<int>(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    // Camera
    auto focal_length = 1.0;
    auto viewport_height = 2.0;
    auto viewport_width = viewport_height * (static_cast<double>(image_width)/image_height);
    auto camera_center = point3(0, 0, 0);

    // Calculate the vectors across the horizontal and down the vertical viewport edges.
    auto viewport_u = vec3(viewport_width, 0, 0);
    auto viewport_v = vec3(0, -viewport_height, 0);

    // Calculate the horizontal and vertical delta vectors from pixel to pixel.
    auto pixel_delta_u = viewport_u / image_width;
    auto pixel_delta_v = viewport_v / image_height;

    // Calculate the location of the upper left pixel.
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
            auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
            auto ray_direction = pixel_center - camera_center;
            ray r(camera_center, ray_direction);

            color pixel_color = ray_color(r);
            write_color(std::cout, pixel_color);
        }
    }

    std::clog << "\rDone.                 \n";
}
