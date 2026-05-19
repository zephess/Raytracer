#pragma once
#include "HitRecord.h"
#include "Ray.h"
class Material

{
	public:
		virtual ~Material() = default;
		virtual bool Scatter(const Ray& rIn, const HitRecord& rec, glm::vec3& attenuation, Ray& scattered) const { return false; };
		static float schlickFresnel(float cosTheta, float ior) {
			float r0 = (1.0f - ior) / (1.0f + ior);
			r0 = r0 * r0;
			return r0 + (1.0f - r0) * pow((1.0f - cosTheta), 5.0f);
		}
		virtual glm::vec3 Emitted() const { return glm::vec3(0.0f); }
		glm::vec3 randomUnitVector() const;
};


class Lambertian : public Material {
public:
	Lambertian(const glm::vec3& a) : albedo(a) {};
	bool Scatter(const Ray& rIn, const HitRecord& rec, glm::vec3& attenuation, Ray& scattered) const override;
	
private:
	glm::vec3 albedo;
};

class Metal : public Material {

public:
	Metal(const glm::vec3& a, float fuzz) : albedo(a), fuzz(fuzz < 1 ? fuzz : 1){};
	bool Scatter(const Ray& rIn, const HitRecord& rec, glm::vec3& attenuation, Ray& scattered) const override;
	
private:
	glm::vec3 albedo;
	float fuzz;
};


class Dielectric : public Material {
public:
	Dielectric(float indexOfRefraction) : ir(indexOfRefraction) {};
	bool Scatter(const Ray& rIn, const HitRecord& rec, glm::vec3& attenuation, Ray& scattered) const override;

private:
	float ir; // Index of Refraction
};

class Emissive : public Material {
public:
	Emissive(const glm::vec3& color) : emitColor(color) {};
	bool Scatter(const Ray& rIn, const HitRecord& rec, glm::vec3& attenuation, Ray& scattered) const override {
		return false;
	}
	glm::vec3 Emitted() const override { return emitColor; }
private:
	glm::vec3 emitColor;
};