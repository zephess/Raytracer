#pragma once
#include <vector>
#include <GLM/glm.hpp>
#include "GCP_GFX_Framework.h"
#include <thread>
class Framebuffer;

class BilateralFilter
{
public:
	BilateralFilter() = default;
	static void FilterChunk(const std::vector<glm::vec3>& input, std::vector<glm::vec3>& output, int width, int height, int startY, int endY, float sigmaSpatial, float sigmaRange, std::atomic<int>& linesDone);
};

