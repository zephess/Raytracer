#include "Camera.h"
#include "GCP_GFX_Framework.h"
#include <thread>
#include <random>

Camera::Camera(glm::vec3 lookFrom, glm::vec3 lookAt, glm::vec3 vup, float vfov, float aspectRatio, glm::ivec2 size, Framebuffer* mainBuffer)
	: _mainBuffer(mainBuffer), screenSize(size)
{

	pixelSampleScale = 1.0f / float(SAMPLES_PER_PIXEL);

	origin = lookFrom;
	float theta = glm::radians(vfov);
	float halfHeight = tan(theta / 2);
	float viewportHeight = 2.0f * halfHeight;
	float viewportWidth = aspectRatio * viewportHeight;

	glm::vec3 w = glm::normalize(lookFrom - lookAt);
	glm::vec3 u = glm::normalize(glm::cross(vup, w));
	glm::vec3 v = glm::cross(w, u);

	horizontal = viewportWidth * u;
	vertical = viewportHeight * v;
	lowerLeftCorner = origin - horizontal / 2.0f - vertical / 2.0f - w;

	
}

Ray Camera::getRay(float u, float v)
{
	glm::vec3 direction = lowerLeftCorner + u * horizontal + v * vertical - origin;
	return Ray(origin, glm::normalize(direction));
}




void Camera::RenderScene(Raytracer& rt)
{
	std::atomic<int> scanlinesDone(0);
	const int numThreads = std::thread::hardware_concurrency();
	std::vector<std::thread> threads;

	int rowsPerThread = screenSize.y / numThreads;
	for (int i = 0; i < numThreads; ++i)
	{
		int startY = i * rowsPerThread;
		int endY = (i == numThreads - 1) ? screenSize.y : startY + rowsPerThread;
		threads.emplace_back(&Camera::RenderChunk, this, std::ref(rt), startY, endY, std::ref(scanlinesDone));
	}
	while (scanlinesDone < screenSize.y)
	{
		printf("Progress: %d/%d scanlines rendered\r", scanlinesDone.load(), screenSize.y);
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	for (auto& t : threads)
	{
		t.join();
	}
	// Placeholder for rendering logic
}

void Camera::RenderChunk(Raytracer& rt, int startY, int endY, std::atomic<int>& linesDone)

{
	thread_local std::mt19937 rng(std::random_device{}());
	std::uniform_real_distribution<float> dist(0.0f, 1.0f);
	for (int y = startY; y < endY; ++y)
	{
		for (int x = 0; x < screenSize.x; ++x)
		{
			glm::vec3 pixelColor(0.0f);
			//printf("Rendering Scanline %d/%d\r", y, screenSize.y);
			// Orthographic primary ray: origin at pixel (x,y,0), direction into scene -Z
			for (int sample = 0; sample < SAMPLES_PER_PIXEL; ++sample)
			{
				// Anti-aliasing by jittering within the pixel
				float u = (x + dist(rng)) / screenSize.x;
				float v = (y + dist(rng)) /screenSize.y;
				Ray ray = getRay(u, v);
				pixelColor += rt.TraceRay(ray, MAX_DEPTH);
			}
			pixelColor *= pixelSampleScale;
			pixelColor = glm::sqrt(pixelColor); // Gamma correction
			pixelColor = glm::clamp(pixelColor, 0.0f, 1.0f);
			_mainBuffer->DrawPixel(glm::ivec2(x, y), pixelColor);
		}
		linesDone++;
	}
}