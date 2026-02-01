#ifndef HITTABLE_HXX
#define HITTABLE_HXX

#include "ray.hxx"

class interval;

// Classe stockant les informations d'une intersection
class hit_record
{
public:
    point3 p;
    vec3 normal;
    double t;
    bool front_face;

    void set_face_normal(const ray& r, const vec3& outward_normal) {
        front_face = dot(r.direction(), outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

// Classe abstraite représentant tout objet pouvant être intersecté par un rayon
class hittable
{
public:
    virtual ~hittable() = default;

    virtual bool hit(const ray &r, interval ray_t, hit_record &rec) const = 0;
};

#endif