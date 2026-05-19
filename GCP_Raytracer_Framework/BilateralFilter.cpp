#include "BilateralFilter.h"


void BilateralFilter::FilterChunk(const std::vector<glm::vec3>& input, std::vector<glm::vec3>& output, int width, int height, int startY, int endY, float sigmaSpatial, float sigmaRange, std::atomic<int>& linesDone) {
	glm::vec3* filterBuffer = new glm::vec3[width * height];
	int radius = int(2.0f * sigmaSpatial);
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			glm::vec3 center = input[y * width + x];
			glm::vec3 sum(0.0f);
			float weightSum = 0.0f;
			for (int dy = -radius; dy <= radius; ++dy) {
				int ny = y + dy;
				if (ny < 0 || ny >= height) continue;
				for (int dx = -radius; dx <= radius; ++dx) {
					int nx = x + dx;
					if (nx < 0 || nx >= width) continue;
					glm::vec3 neighbor = input[ny * width + nx];
					float spatialDist2 = float(dx * dx + dy * dy);
					float rangeDist2 = glm::dot(neighbor - center, neighbor - center);
					float spatialWeight = exp(-spatialDist2 / (2.0f * sigmaSpatial * sigmaSpatial));
					float rangeWeight = exp(-rangeDist2 / (2.0f * sigmaRange * sigmaRange));
					float weight = spatialWeight * rangeWeight;
					sum += neighbor * weight;
					weightSum += weight;
				}
			}
			output[y * width + x] = sum / weightSum;
		}
		linesDone++;
	}
}