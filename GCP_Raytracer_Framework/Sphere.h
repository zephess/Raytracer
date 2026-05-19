#pragma once
#include <GLM/glm.hpp>
#include "Ray.h"
#include "Material.h"
#include "HitRecord.h"
class Sphere : public Hittable
{
public:
	Sphere(glm::vec3 position, float r, glm::vec3 c, std::shared_ptr<Material> mat);
	float Intersect(const Ray& ray);
	glm::vec3 Shade(Ray& r, const Hittable& world, int depth, Raytracer& rt);
	bool hit(const Ray& r, float rayMin, float rayMax, HitRecord& rec) const override;
	
	
	void SetPosition(glm::vec3 position);
	void SetRadius(float r);
	void SetColor(glm::vec3 c);
	
	glm::vec3 GetNormal(const glm::vec3& point);
	glm::vec3 GetRandomNormal();
	glm::vec3 randomPointOnHemisphere(const glm::vec3& normal);
	glm::vec3 GetPosition() const { return pos; }
	float GetRadius() const { return radius; }
	
	glm::vec3 GetColor() const { return color; }
	float getShininess() const { return shininess; }
	float getReflectivity() const { return reflectivity; }
	float getTransparency() const { return transparency; }
	float getIOR() const { return ior; }

private:
	glm::vec3 pos;
	float radius;
	glm::vec3 color;
	float shininess;
	float reflectivity;
	float transparency;
	float ior;
	std::shared_ptr<Material> mat;

};

