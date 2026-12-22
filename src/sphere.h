#pragma once
#include "hittable.h"
#include "vec3.h"

class sphere :public hittable {
private:
	point3 center;
	double radius;
public:
	sphere(const point3& center, double radius) : center(center), radius(std::fmax(0.0, radius));

	bool hit(const ray& r, double ray_tmin, double ray_tmax, hit_record& rec)const override {
		vec3 oc = center - r.origin();
		auto a = r.direction().length_squared();
		auto b_prime = dot(r.direction(), oc);
		auto c = oc.length_squared() - radius * radius;

		auto D = b_prime * b_prime - a * c;
		if (D < 0) return false;
		auto sqrtd = std::sqrt(D);
		auto root = (b_prime - sqrtd) / a;

		if (root <= ray_tmin || ray_tmax <= root) {
			root = (b_prime + sqrtd) / a;
			if (root <= ray_tmin || ray_tmax <= root) return false;
		}
		rec.t = root;
		rec.normal = (rec.p - center) / radius;
		rec.p = r.at(rec.t);
		vec3 outward_normal = (rec.p - center) / radius;
		rec.set_face_normal(r, outward_normal);
		return true;
	}
};