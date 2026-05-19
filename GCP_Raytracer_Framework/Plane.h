#pragma once
#include "HitRecord.h"
class Plane : public Hittable
{
public:
	Plane(glm::vec3 point, glm::vec3 normal, std::shared_ptr<Material> mat)
		: point(point), normal(glm::normalize(normal)), mat(mat) {
	};
	virtual bool hit(const Ray& r, float rayMin, float rayMax, HitRecord& rec) const;
		


private:
	glm::vec3 point;
	glm::vec3 normal;
	std::shared_ptr<Material> mat;
	
};

