#pragma once
#include <GLM/glm.hpp>
#include "Ray.h"
#include <vector>
#include <memory>

class Material;


class HitRecord
{
public:
	glm::vec3 point;
	glm::vec3 normal;
	float t;
	bool frontFace;
	std::shared_ptr<Material> matPtr;

	void setFaceNormal(const Ray& r, const glm::vec3& outwardNormal);
};

class Hittable {
public:
	virtual ~Hittable() = default;
	virtual bool hit(const Ray& r, float rayMin, float rayMax, HitRecord& rec) const = 0;
};

class HittableList : public Hittable {
public:
	std::vector<std::shared_ptr<Hittable>> objects;
	HittableList() {}
	HittableList(std::shared_ptr<Hittable> object) { add(object); }
	void clear() { objects.clear(); }

	void add(std::shared_ptr<Hittable> object) { objects.push_back(object); }

	virtual bool hit(const Ray& r, float rayMin, float rayMax, HitRecord& rec) const override {
		HitRecord tempRec;
		bool hitAnything = false;
		float closestSoFar = rayMax;
		for (const auto& object : objects) {
			if (object->hit(r, rayMin, closestSoFar, tempRec)) {
				hitAnything = true;
				closestSoFar = tempRec.t;
				rec = tempRec;
			}
		}
		return hitAnything;
	}
};

