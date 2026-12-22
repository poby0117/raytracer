#include<iostream>
#include"vec3.h"
#include"color.h"
#include"ray.h"


color ray_color(const ray& r);
double hit_sphere(const point3& center, double radius, const ray& r);



int main() {
	auto aspect_ratio = 16.0 / 9.0;
	int image_width = 400;
	int image_height = std::max(1, int(image_width/aspect_ratio));

	auto focal_length = 1.0;
	auto viewport_height = 2.0;
	auto viewport_width = viewport_height * (double(image_width) / image_height);
	//real-value 이기에 1 미만이어도 괜찮음
	// image와 viewport의 비율을 일치시켜야하기에 width 계산시 ratio 대신 image 값 사용
	auto camera_center = point3(0, 0, 0);

	auto viewport_u = vec3(viewport_width, 0, 0);
	auto viewport_v = vec3(0, -viewport_height, 0); //inverted

	auto pixel_delta_u = viewport_u / image_width;
	auto pixel_delta_v = viewport_v / image_height;

	auto viewport_upper_left = camera_center - vec3(0, 0, focal_length) - viewport_u / 2 - viewport_v / 2;
	//Viewport 좌상단 구하기 -> 카메라 중심으로부터 x,y,z,값 빼기;
	auto pixel00_loc = viewport_upper_left + pixel_delta_u / 2 + pixel_delta_v / 2;


	//render
	std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
	for (int j = 0; j < image_height; j++) {
		std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
		for (int i = 0; i < image_width; i++) {
			auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
			auto ray_direction = pixel_center - camera_center;
			ray r(camera_center, ray_direction);

			color pixel_color = ray_color(r);
			write_color(std::cout, pixel_color);
		}
	}
	std::clog << "\rDone.         \n";

	return 0;
}

color ray_color(const ray& r) {
	auto t = hit_sphere(point3(0, 0, -1), 0.5, r);
	if (t > 0.0) {
		vec3 N = unit_vector(r.at(t) - vec3(0, 0, -1));
		return 0.5 * color(N.x() + 1, N.y() + 1, N.z() + 1);
	}

	vec3 unit_direction = unit_vector(r.direction());
	auto a = 0.5 * (unit_direction.y() + 1.0); //y 성분을 -1~1에서 0~1로 변환
	return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.85, 0.7, 1.0);
}

double hit_sphere(const point3& center, double radius, const ray& r) {
	vec3 oc = center - r.origin();
	auto a = r.direction().length_squared();
	auto b_prime = dot(r.direction(), oc);
	auto c = oc.length_squared() - radius * radius;

	auto D = b_prime*b_prime - a * c;
	if (D >= 0) return (b_prime - std::sqrt(D)) / a;
	else return -1.0;
}