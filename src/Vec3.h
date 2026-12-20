#pragma once

#include<iostream>
#include<cmath>
#include <stdexcept>
constexpr double eps = 1e-15;

class vec3 {
private:
	double e[3];
	
public:
	vec3() :e{ 0,0,0 } {}
	vec3(double x, double y, double z) :e{ x,y,z } {}

	double x()const { return e[0]; }
	double y()const { return e[1]; }
	double z()const { return e[2]; }

	double operator[](int i)const { return e[i]; }
	double& operator[](int i) { return e[i]; }

	vec3 operator- ()const {
		return vec3(-e[0], -e[1], -e[2]);
	}
	vec3 operator+(const vec3& v)const {
		return vec3(e[0] + v.x(), e[1] + v.y(), e[2] + v.z());
	}
	vec3 operator-(const vec3& v)const {
		return vec3(e[0] - v.x(), e[1] - v.y(), e[2] - v.z());
	}
	vec3 operator*(const vec3& v)const { //Hadamard product
		return vec3(e[0] * v.x(), e[1] * v.y(), e[2] * v.z());
	}
	vec3 operator*(double x)const {
		return vec3(e[0] * x, e[1] * x, e[2] * x);
	}
	vec3 operator/(double x)const {
		if (std::abs(x)<eps)  throw std::runtime_error("Division by zero");
		return vec3(e[0] / x, e[1] / x, e[2] / x);
	}
	vec3& operator+=(const vec3& v) {
		e[0] += v.x(); e[1] += v.y(); e[2] += v.z();
		return *this;
	}
	vec3& operator-=(const vec3& v) {
		e[0] -= v.x(); e[1] -= v.y(); e[2] -= v.z();
		return *this;
	}
	vec3& operator*=(const vec3& v) {
		e[0] *= v.x(); e[1] *= v.y(); e[2] *= v.z();
		return *this;
	}
	vec3& operator*=(double x) {
		e[0] *= x; e[1] *= x; e[2] *= x;
		return *this;
	}
	vec3& operator/=(double x) {
		if (std::abs(x)<eps)  throw std::runtime_error("Division by zero");
		e[0] /= x; e[1] /= x; e[2] /= x;
		return *this;
	}


	double length() const{
		return sqrt(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
	}
	double length_squared()const {
		return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
	}

};
using point3 = vec3;

inline vec3 operator*(double x, const vec3&v) {
	return v*x;
}



inline double dot(const vec3& u, const vec3& v) {
	return u.x() * v.x() + u.y() * v.y() + u.z() * v.z();
}

inline vec3 cross(const vec3& u, const vec3& v) {
	double x = u.y() * v.z() - u.z() * v.y();
	double y = - u.x() * v.z() + u.z() * v.x();
	double z = u.x() * v.y() - u.y() * v.x();
	return vec3(x, y, z);
}

inline vec3 unit_vector(const vec3& u) {
	return u / u.length();;
}

inline std::ostream& operator<<(std::ostream& out, const vec3& u) {
	return out << u.x() << ' ' << u.y() << ' ' << u.z();
}

