#ifndef HITTABLE_LIST_H
#define HITTABLE_LIST_H

#include "hittable.h"

#include <vector>

class hittable_list : public hittable {
  public:
    std::vector<shared_ptr<hittable>> objects;

    // creates an empty hittable list
    hittable_list() {}

    // creates a hittable list with one object
    hittable_list(shared_ptr<hittable> object) {
        add(object);
    }

    // removes all objects from the list
    void clear() {
        objects.clear();
    }

    // adds an object to the list
    void add(shared_ptr<hittable> object) {
        objects.push_back(object);
    }

    // checks for intersections with all objects in the list
    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        hit_record temp_rec;
        bool hit_anything = false;
        double closest_so_far = ray_t.max;   // current nearest intersection distance

        // iterate through all objects, keeping the closest hit
        for (const auto& obj : objects) {
            if (obj->hit(r, interval(ray_t.min, closest_so_far), temp_rec)) {
                hit_anything = true;
                closest_so_far = temp_rec.t;
                rec = temp_rec;               // update record with new closest hit
            }
        }

        return hit_anything;
    }
};

#endif