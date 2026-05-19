#pragma once
#include <GLM/glm.hpp>
#include <vector>
#include "Sphere.h"
#include "Camera.h"
#include "Ray.h"
class Raytracer
{
public:
	Raytracer();
	
	void AddObject(Hittable* object);
	glm::vec3 TraceRay(Ray& ray, int depth = 0);
	//std::vector<Sphere*> GetObjects() const { return objects; }
	float SchlickFresnel(float cosTheta, float ior);

	void SetLightPosition(glm::vec3 lightPos) { lightPosition = lightPos; }
	glm::vec3 GetLightPosition() const { return lightPosition; }
	glm::vec3 Scatter(Ray& ray, int depth, glm::vec3 colour);
private:
	HittableList world;
	//std::vector<Sphere*> objects;
	glm::vec3 lightPosition = glm::vec3(0.0f, 0.0f, 10.0f);

	
};

