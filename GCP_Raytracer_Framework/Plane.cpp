#include "Plane.h"

bool Plane::hit(const Ray& r, float rayMin, float rayMax, HitRecord& rec) const
{
	float denom = glm::dot(normal, r.dir);
	if(fabs(denom) < 1e-4f){
		return false;
	}

	float t = glm::dot(point - r.origin, normal) / denom;
	if (t < rayMin || t > rayMax) {
		return false;
	}
	rec.t = t;
	rec.point = r.origin + r.dir * rec.t;
	rec.setFaceNormal(r, normal);
	rec.matPtr = mat;
	return true;
}