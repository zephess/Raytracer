#include "Material.h"

bool Lambertian::Scatter(const Ray& rIn, const HitRecord& rec, glm::vec3& attenuation, Ray& scattered) const
{
	glm::vec3 scatterDirection = rec.normal + randomUnitVector();
	// Catch degenerate scatter direction
	if (glm::length(scatterDirection) < 1e-8)
		scatterDirection = rec.normal;
	scattered = Ray(rec.point, glm::normalize(scatterDirection));
	attenuation = albedo;
	return true;
}

glm::vec3 Material::randomUnitVector() const {
	while (true) {
		glm::vec3 p(
			2.0f * rand() / RAND_MAX - 1.0f,
			2.0f * rand() / RAND_MAX - 1.0f,
			2.0f * rand() / RAND_MAX - 1.0f
		);
		if (glm::dot(p, p) >= 1.0f) continue;
		return glm::normalize(p);
	}
}


bool Metal::Scatter(const Ray& rIn, const HitRecord& rec, glm::vec3& attenuation, Ray& scattered) const
{
	glm::vec3 reflected = glm::reflect(rIn.dir, rec.normal);
	reflected = glm::normalize(reflected) + (fuzz * randomUnitVector());
	scattered = Ray(rec.point, reflected);
	attenuation = albedo;
	return (glm::dot(scattered.dir, rec.normal) > 0);
}

bool Dielectric::Scatter(const Ray& rIn, const HitRecord& rec, glm::vec3& attenuation, Ray& scattered) const
{
	attenuation = glm::vec3(1.0f, 1.0f, 1.0f);
	float refractionRatio = rec.frontFace ? (1.0f / ir) : ir;
	
	glm::vec3 unitDirection = glm::normalize(rIn.dir);
	float cosTheta = glm::min(glm::dot(-unitDirection, rec.normal), 1.0f);
	float sinTheta = glm::sqrt(1.0f - cosTheta * cosTheta);
	bool cannotRefract = refractionRatio * sinTheta > 1.0f;
	glm::vec3 direction;

	float reflectProb = schlickFresnel(cosTheta, refractionRatio);
	if (cannotRefract || ((float)rand() / (float)RAND_MAX) < reflectProb) {
		direction = glm::reflect(unitDirection, rec.normal);
	}
	else {
		direction = glm::refract(unitDirection, rec.normal, refractionRatio);
	}
	scattered = Ray(rec.point, direction);

	
	return true;
}