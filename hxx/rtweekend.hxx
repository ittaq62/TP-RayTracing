#ifndef RTWEEKEND_HXX
#define RTWEEKEND_HXX

#include <cmath>
#include <cstdlib>
#include <limits>
#include <memory>

// Usings
using std::shared_ptr;
using std::make_shared;
using std::sqrt;

// Constants
const double pi = 3.1415926535897932385;

// Utility Functions
inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

// Retourne un nombre aléatoire dans [0,1)
inline double random_double() {
    return rand() / (RAND_MAX + 1.0);
}

// Retourne un nombre aléatoire dans [min,max)
inline double random_double(double min, double max) {
    return min + (max - min) * random_double();
}

// Common Headers
#include "ray.hxx"
#include "vec3.hxx"

// Fonctions pour vecteurs aléatoires (après inclusion de vec3.hxx)
inline vec3 random_vec3() {
    return vec3(random_double(), random_double(), random_double());
}

inline vec3 random_vec3(double min, double max) {
    return vec3(random_double(min,max), random_double(min,max), random_double(min,max));
}

inline vec3 random_in_unit_sphere() {
    while (true) {
        auto p = random_vec3(-1, 1);
        if (p.length_squared() < 1)
            return p;
    }
}

inline vec3 random_unit_vector() {
    return unit_vector(random_in_unit_sphere());
}

inline vec3 random_on_hemisphere(const vec3& normal) {
    vec3 on_unit_sphere = random_unit_vector();
    if (dot(on_unit_sphere, normal) > 0.0)
        return on_unit_sphere;
    else
        return -on_unit_sphere;
}

#endif