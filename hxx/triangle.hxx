#ifndef TRIANGLE_HXX
#define TRIANGLE_HXX

#include "hittable.hxx"
#include "interval.hxx"
#include "vec3.hxx"

class triangle : public hittable
{
public:
    triangle(point3 _v0, point3 _v1, point3 _v2) : v0(_v0), v1(_v1), v2(_v2) {}

    bool hit(const ray &r, interval ray_t, hit_record &rec) const override
    {
        const double EPSILON = 0.0000001;

        vec3 edge1 = v1 - v0;
        vec3 edge2 = v2 - v0;

        vec3 h = cross(r.direction(), edge2);
        double a = dot(edge1, h);

        // Le rayon est parallèle au triangle
        if (a > -EPSILON && a < EPSILON)
            return false;

        double f = 1.0 / a;
        vec3 s = r.origin() - v0;
        double u = f * dot(s, h);

        // Le point d'intersection est en dehors du triangle
        if (u < 0.0 || u > 1.0)
            return false;

        vec3 q = cross(s, edge1);
        double v = f * dot(r.direction(), q);

        // Le point d'intersection est en dehors du triangle
        if (v < 0.0 || u + v > 1.0)
            return false;

        double t = f * dot(edge2, q);

        // Vérifie que t est dans l'intervalle acceptable
        if (!ray_t.surrounds(t))
            return false;

        rec.t = t;
        rec.p = r.at(rec.t);
        vec3 outward_normal = unit_vector(cross(edge1, edge2));
        rec.set_face_normal(r, outward_normal);

        return true;
    }

private:
    point3 v0, v1, v2;
};

#endif