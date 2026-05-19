#include "HitRecord.h"

void HitRecord::setFaceNormal(const Ray& r, const glm::vec3& outwardNormal)
{
	frontFace = glm::dot(r.dir, outwardNormal) < 0.0f;
	normal = frontFace ? outwardNormal : -outwardNormal;
}