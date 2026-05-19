#include "Raytracer.h"
#include <limits>
#include <cstdio>
#include "HitRecord.h"
#include <GLM/gtc/random.hpp>
#include <iostream>
#include <memory>
#include "Material.h"
float WINSIZE_X = 640.0f;
float WINSIZE_Y = 480.0f;

Raytracer::Raytracer()
{

}

void Raytracer::AddObject(Hittable* object)
{
	world.add(std::shared_ptr<Hittable>(object));
}


glm::vec3 Raytracer::TraceRay(Ray& ray, int depth)
{
	if (depth <= 0) {
		return glm::vec3(0.0f);
	}

	if (depth < 20) {
		float p = 0.8f;
		if(rand() / (float)RAND_MAX > p) {
			return glm::vec3(0.0f);
		}
	}
	
	glm::vec3 hitPos(0.0f);
	glm::vec3 colour(0.0f);
	HitRecord rec;

	float closestT = std::numeric_limits<float>::infinity();
	HitRecord tempRec;

	for (int i = 0; i < world.objects.size(); ++i) {
		if (world.objects[i]->hit(ray, 0.001f, closestT, tempRec)) {
			closestT = tempRec.t;
			rec = tempRec;
			
			
		}
	}

	if (closestT < std::numeric_limits<float>::infinity()) {
		glm::vec3 emitted = rec.matPtr->Emitted();
		Ray scattered;
		glm::vec3 attenuation;
		if (rec.matPtr->Scatter(ray, rec, attenuation, scattered)) {
			return emitted + attenuation * TraceRay(scattered, depth - 1);
		}
		return emitted;
		
	}

	else {
		return glm::vec3(0.0f, 0.0f, 0.0f); // Background color
	}
}