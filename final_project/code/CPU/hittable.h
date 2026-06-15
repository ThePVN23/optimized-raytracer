#ifndef HITTABLE_H
#define HITTABLE_H

class material;

// record of a ray intersection with a hittable object
class hit_record {
  public:
    point3 p;                       // point of intersection
    vec3 normal;                    // surface normal at intersection
    shared_ptr<material> mat;      // material of the hit object
    double t;                       // ray parameter at intersection
    bool front_face;                // true if ray hits front face

    // determines whether the hit was on the front face or back face
    void set_face_normal(const ray& r, const vec3& outward_normal) {
        front_face = dot(r.direction(), outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

// abstract base class for all objects that can be hit by rays
class hittable {
  public:
    virtual ~hittable() = default;
    virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const = 0;
};

#endif