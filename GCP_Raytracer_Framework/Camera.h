#pragma once
#include <GLM/glm.hpp>
#include "Ray.h"
#include "Raytracer.h"
#include <atomic>
class Framebuffer;

class Camera
{
public:
	
	Camera(glm::vec3 lookFrom, glm::vec3 lookAt, glm::vec3 vup, float vfov, float aspectRatio, glm::ivec2 size, Framebuffer* mainBuffer);
	
	Ray getRay(float u, float v);
	void RenderScene(Raytracer& rt);
	void RenderChunk(Raytracer& rt, int startY, int endY, std::atomic<int>& linesDone);
    
	glm::vec3 sampleSquare() {
		return glm::vec3(static_cast <float> (rand()) / static_cast <float> (RAND_MAX) -0.5f,
			static_cast <float> (rand()) / static_cast <float> (RAND_MAX) - 0.5f,
			0.0f);
	}
private:
	glm::vec3 origin;
	glm::vec3 lowerLeftCorner;
	glm::vec3 horizontal;
	glm::vec3 vertical;
	glm::ivec2 screenSize;
	glm::mat4 viewMatrix;
	glm::mat4 projectionMatrix;

	Framebuffer* _mainBuffer;

	int WINSIZE_X = 640;
	int WINSIZE_Y = 480;
	int SAMPLES_PER_PIXEL = 300;
	int MAX_DEPTH = 40;
	float pixelSampleScale;
};

