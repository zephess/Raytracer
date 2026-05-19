#include "Sphere.h"
#include <GLM/glm.hpp>
#include <limits>
#include <cmath>
#include <iostream>
#include <random>
#include "Raytracer.h"
Sphere::Sphere(glm::vec3 position, float r, glm::vec3 c, std::shared_ptr<Material> mat)
	: pos(position), radius(r), color(c), mat(mat)
{
}



bool Sphere::hit(const Ray& r, float rayMin, float rayMax, HitRecord& rec) const
{
	glm::vec3 oc = r.origin - pos;
	float a = glm::dot(r.dir, r.dir);
	float b = glm::dot(oc, r.dir);
	float c = glm::dot(oc, oc) - radius * radius;
	float discriminant = b * b - a * c;
	if (discriminant < 0.0f) {
		return false;
	}
	float sqrtD = std::sqrt(discriminant);
	float t0 = (-b - sqrtD) / a;
	if (t0 < rayMin || rayMax < t0) {
		t0 = (-b + sqrtD) / a;
		if (t0 < rayMin || rayMax < t0) {
			return false;
		}
	}
	rec.t = t0;
	rec.point = r.origin + r.dir * rec.t;
	glm::vec3 outwardNormal = (rec.point - pos) / radius;
	rec.setFaceNormal(r, outwardNormal);
	rec.matPtr = mat;
	return true;
}
glm::vec3 Sphere::GetNormal(const glm::vec3& point)
{
    return glm::normalize(point - pos);
}

glm::vec3 Sphere::GetRandomNormal() {
	while (true) {
		glm::vec3 p(
			2.0f * static_cast<float>(rand()) / RAND_MAX - 1.0f,
			2.0f * static_cast<float>(rand()) / RAND_MAX - 1.0f,
			2.0f * static_cast<float>(rand()) / RAND_MAX - 1.0f
		);
		//printf("p: %f, %f, %f\n", p.x, p.y, p.z);
		float len2 = glm::dot(p, p);
		if (1e-4f < len2 && len2 <= 1.0f) {
			return p / std::sqrt(len2);
		}
	}
}

glm::vec3 Sphere::randomPointOnHemisphere(const glm::vec3& normal) {
	glm::vec3 onUnitSphere = GetRandomNormal();
	if (glm::dot(onUnitSphere, normal) > 0.0f) {
		return onUnitSphere;
	}
	else {
		return -onUnitSphere;
	}
}
glm::vec3 Sphere::Shade(Ray& ray, const Hittable& world, int depth, Raytracer& rt)
{
	//printf("Depth: %d\n", depth);
	if (depth <= 0) {
		return glm::vec3(0.0f, 0.0f, 0.0f);
	}

	HitRecord rec;
	if (world.hit(ray, 1e-4f, std::numeric_limits<float>::infinity(), rec)) {
		Ray scatteredRay;
		glm::vec3 attenuation;
		if (rec.matPtr->Scatter(ray, rec, attenuation, scatteredRay)) {
			return attenuation * rt.TraceRay(scatteredRay, depth - 1);

		}
		return glm::vec3(0.0f);

	}
	glm::vec3 unitDir = glm::normalize(ray.dir);
	float t = 0.5f * (unitDir.y + 1.0f);
	return (1.0f - t) * glm::vec3(1.0f, 1.0f, 1.0f) + t * glm::vec3(0.5f, 0.7f, 1.0f);
}