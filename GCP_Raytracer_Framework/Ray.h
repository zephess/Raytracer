#pragma once
#include <GLM/glm.hpp>
class Sphere;
class Raytracer;
class HitRecord;

class Ray
{
	friend class Sphere;
	friend class Raytracer;
	friend class HitRecord;
	friend class Metal;
	friend class Lambertian;
	friend class Dielectric;
	friend class Plane;

public:
	Ray() = default;
	Ray(glm::vec3 origin, glm::vec3 direction);
private:
	glm::vec3 origin;
	glm::vec3 dir;

};

