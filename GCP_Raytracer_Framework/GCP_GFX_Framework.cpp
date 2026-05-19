#include "GCP_GFX_Framework.h"
#include "Camera.h"
#include "Ray.h"
#include "Sphere.h"
#include "Raytracer.h"
#include "Plane.h"
#include <GL/glew.h>
#include "BilateralFilter.h"

// Handles local (CPU side) and OpenGL framebuffer functionality




// An initialisation function, mainly for GLEW
// This will also print to console the version of OpenGL we are using
bool InitGL()
{
	// GLEW has a problem with loading core OpenGL
	// See here: https://www.opengl.org/wiki/OpenGL_Loading_Library
	// The temporary workaround is to enable its 'experimental' features
	glewExperimental = GL_TRUE;

	GLenum err = glewInit();
	if (GLEW_OK != err)
	{
		/* Problem: glewInit failed, something is seriously wrong. */
		std::cerr << "Error: GLEW failed to initialise with message: " << glewGetErrorString(err) << std::endl;
		return false;
	}
	std::cout << "INFO: Using GLEW " << glewGetString(GLEW_VERSION) << std::endl;

	std::cout << "INFO: OpenGL Vendor: " << glGetString(GL_VENDOR) << std::endl;
	std::cout << "INFO: OpenGL Renderer: " << glGetString(GL_RENDERER) << std::endl;
	std::cout << "INFO: OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "INFO: OpenGL Shading Language Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

	return true;
}


// This creates a Vertex Array Object for a single triangle
// The VAO stores one or more Vertex Buffer Objects
// The VBOs store the actual vertex data (e.g. one each for positions, colours, texture coords etc)
// The VAO tells the server how to actually interpret and use the VBO data
GLuint CreateTriangleVAO()
{
	// Variable for storing our VAO
	// OpenGL has its own defined datatypes - a 'GLuint' is basically an unsigned int
	GLuint VAO = 0;
	// Creates one VAO
	glGenVertexArrays(1, &VAO);
	// 'Binding' something makes it the current one we are using
	// This is like activating it, so that subsequent function calls will work on this item
	glBindVertexArray(VAO);

	// Simple vertex data for a triangle
	// OpenGL is happy for us to work with 2D coordinates if we want
	float vertices[] = {
		 -1.0f, -1.0f,
		  1.0f, -1.0f,
		 -1.0f,  1.0f,

		  1.0f, -1.0f,
		  1.0f,  1.0f,
		 -1.0f,  1.0f
	};

	// Variable for storing a VBO
	GLuint buffer = 0;
	// Create a generic 'buffer'
	glGenBuffers(1, &buffer);
	// Tell OpenGL that we want to activate the buffer and that it's a VBO
	glBindBuffer(GL_ARRAY_BUFFER, buffer);
	// With this buffer active, we can now send our data to OpenGL
	// We need to tell it how much data to send
	// We can also tell OpenGL how we intend to use this buffer - here we say GL_STATIC_DRAW because we're only writing it once
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 12, vertices, GL_STATIC_DRAW);

	// This tells OpenGL how we link the vertex data to the shader
	// (We will look at this properly in the lectures)
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);


	// Unbind for neatness, it just makes life easier
	// As a general tip, especially as you're still learning, for each function that needs to do something specific try to return OpenGL in the state you found it in
	// This means you will need to set the states at the beginning of your function and set them back at the end
	// If you don't do this, your function could rely on states being set elsewhere and it's easy to lose track of this as your project grows
	// If you then change the code from elsewhere, your current code could mysteriously stop working properly!
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// Technically we can do this, because the enabled / disabled state is stored in the VAO
	glDisableVertexAttribArray(0);

	return VAO;
}

// Draws the VAO
void DrawVAOTris(GLuint VAO, int numVertices, GLuint shaderProgram)
{
	// Ok, here I like to indent drawing calls - it's just a personal style, you may not like it and that's fine ;)
	// Generally you will need to be activating and deactivating OpenGL states
	// I just find it visually easier if the activations / deactivations happen at different tab depths
	// This can help when things get more complex

	// Activate the shader program
	glUseProgram(shaderProgram);

		// Activate the VAO
		glBindVertexArray(VAO);

			// Tell OpenGL to draw it
			// Must specify the type of geometry to draw and the number of vertices
			glDrawArrays(GL_TRIANGLES, 0, numVertices);

		// Unbind VAO
		glBindVertexArray(0);

	// Technically we can do this, but it makes no real sense because we must always have a valid shader program to draw geometry
	glUseProgram(0);
}

// Useful little function to just check for compiler errors
bool CheckShaderCompiled(GLint shader)
{
	GLint compiled;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
	if (!compiled)
	{
		GLsizei len;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);

		// OpenGL will store an error message as a string that we can retrieve and print
		GLchar* log = new GLchar[len + 1];
		glGetShaderInfoLog(shader, len, &len, log);
		std::cerr << "ERROR: Shader compilation failed: " << log << std::endl;
		delete[] log;

		return false;
	}
	return true;
}


// Loads shaders from file and returns shader program
GLuint LoadShaders(std::string vertFilename, std::string fragFilename)
{
	// OpenGL doesn't provide any functions for loading shaders from file


	std::ifstream vertFile(vertFilename);
	char* vShaderText = NULL;

	if (vertFile.is_open())
	{
		// Find out how many characters are in the file
		vertFile.seekg(0, vertFile.end);
		int length = (int)vertFile.tellg();
		vertFile.seekg(0, vertFile.beg);

		// Create our buffer
		vShaderText = new char[length + 1];

		// Transfer data from file to buffer
		vertFile.read(vShaderText, length);

		// Check it reached the end of the file
		if (!vertFile.eof())
		{
			vertFile.close();
			std::cerr << "WARNING: could not read vertex shader from file: " << vertFilename << std::endl;
			return false;
		}

		// Find out how many characters were actually read
		length = (int)vertFile.gcount();

		// Needs to be NULL-terminated
		vShaderText[length] = 0;

		vertFile.close();
	}
	else
	{
		std::cerr << "WARNING: could not open vertex shader from file: " << vertFilename << std::endl;
		return false;
	}


	std::ifstream fragFile(fragFilename);
	char* fShaderText = NULL;

	if (fragFile.is_open())
	{
		// Find out how many characters are in the file
		fragFile.seekg(0, fragFile.end);
		int length = (int)fragFile.tellg();
		fragFile.seekg(0, fragFile.beg);

		// Create our buffer
		fShaderText = new char[length + 1];

		// Transfer data from file to buffer
		fragFile.read(fShaderText, length);

		// Check it reached the end of the file
		if (!fragFile.eof())
		{
			fragFile.close();
			std::cerr << "WARNING: could not read fragment shader from file: " << fragFilename << std::endl;
			return false;
		}

		// Find out how many characters were actually read
		length = (int)fragFile.gcount();

		// Needs to be NULL-terminated
		fShaderText[length] = 0;

		fragFile.close();
	}
	else
	{
		std::cerr << "WARNING: could not open fragment shader from file: " << fragFilename << std::endl;
		return false;
	}



	// The 'program' stores the shaders
	GLuint _shaderProgram = glCreateProgram();

	// Create the vertex shader
	GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
	// Give GL the source for it
	glShaderSource(vShader, 1, &vShaderText, NULL);
	// Delete buffer
	delete[] vShaderText;
	// Compile the shader
	glCompileShader(vShader);
	// Check it compiled and give useful output if it didn't work!
	if (!CheckShaderCompiled(vShader))
	{
		std::cerr << "ERROR: failed to compile vertex shader" << std::endl;
		return 0;
	}
	// This links the shader to the program
	glAttachShader(_shaderProgram, vShader);

	// Same for the fragment shader
	GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fShader, 1, &fShaderText, NULL);
	// Delete buffer
	delete[] fShaderText;
	glCompileShader(fShader);
	if (!CheckShaderCompiled(fShader))
	{
		std::cerr << "ERROR: failed to compile fragment shader" << std::endl;
		return 0;
	}
	glAttachShader(_shaderProgram, fShader);

	// This makes sure the vertex and fragment shaders connect together
	glLinkProgram(_shaderProgram);
	// Check this worked
	GLint linked;
	glGetProgramiv(_shaderProgram, GL_LINK_STATUS, &linked);
	if (!linked)
	{
		GLsizei len;
		glGetProgramiv(_shaderProgram, GL_INFO_LOG_LENGTH, &len);

		GLchar* log = new GLchar[len + 1];
		glGetProgramInfoLog(_shaderProgram, len, &len, log);
		std::cerr << "ERROR: Shader linking failed: " << log << std::endl;
		delete[] log;

		return 0;
	}


	return _shaderProgram;
}

// Sets up SDL, OpenGL, framebuffer
bool GCP_Framework::Init( glm::ivec2 screenSize )
{
	_screenSize = screenSize;

	// SDL_Init is the main initialisation function for SDL
	// It takes a 'flag' parameter which we use to tell SDL what systems we're going to use
	// Here, we want to use SDL's video system, so we give it the flag for this
	// Incidentally, this also initialises the input event system
	// This function also returns an error value if something goes wrong
	// So we can put this straight in an 'if' statement to check and exit if need be
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		// Something went very wrong in initialisation, all we can do is exit
		std::cout << "Whoops! Something went very wrong, cannot initialise SDL :(" << std::endl;
		return false;
	}



	// This is how we set the context profile
	// We need to do this through SDL, so that it can set up the OpenGL drawing context that matches this
	// (of course in reality we have no guarantee this will be available and should provide fallback methods if it's not!)
	// Anyway, we basically first say which version of OpenGL we want to use
	// So let's say 4.3:
	// Major version number (4):
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	// Minor version number (3):
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	// Then we say whether we want the core profile or the compatibility profile
	// Flag options are either: SDL_GL_CONTEXT_PROFILE_CORE   or   SDL_GL_CONTEXT_PROFILE_COMPATIBILITY
	// We'll go for the core profile
	// This means we are using the latest version and cannot use the deprecated functions
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);




	// Now we have got SDL initialised, we are ready to create a window!
	// These are some variables to help show you what the parameters are for this function
	// You can experiment with the numbers to see what they do
	int winPosX = 100;
	int winPosY = 100;
	int winWidth = _screenSize.x;
	int winHeight = _screenSize.y;
	_SDLwindow = SDL_CreateWindow("GCP Raytracer",  // The first parameter is the window title
		winPosX, winPosY,
		winWidth, winHeight,
		SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);
	// The last parameter lets us specify a number of options
	// Here, we tell SDL that we want the window to be shown and that it can be resized
	// You can learn more about SDL_CreateWindow here: https://wiki.libsdl.org/SDL_CreateWindow?highlight=%28\bCategoryVideo\b%29|%28CategoryEnum%29|%28CategoryStruct%29
	// The flags you can pass in for the last parameter are listed here: https://wiki.libsdl.org/SDL_WindowFlags

	// The SDL_CreateWindow function returns an SDL_Window
	// This is a structure which contains all the data about our window (size, position, etc)
	// We will also need this when we want to draw things to the window
	// This is therefore quite important we don't lose it!



	// The SDL_Renderer is a structure that handles rendering
	// It will store all of SDL's internal rendering related settings
	// When we create it we tell it which SDL_Window we want it to render to
	// That renderer can only be used for this window
	// (yes, we can have multiple windows - feel free to have a play sometime)
	SDL_Renderer* renderer = SDL_CreateRenderer(_SDLwindow, -1, 0);


	// Now that the SDL renderer is created for the window, we can create an OpenGL context for it!
	// This will allow us to actually use OpenGL to draw to the window
	_SDLglcontext = SDL_GL_CreateContext(_SDLwindow);

	// Call our initialisation function to set up GLEW and print out some GL info to console
	if (!InitGL())
	{
		return false;
	}



	// Create the vertex array object for our triangle
	_triangleVAO = CreateTriangleVAO();

	// Create the shaders and link them together into the shader program
	_shaderProgram = LoadShaders("VertShader.txt", "FragShader.txt");

	_mainBuffer = new Framebuffer(winWidth, winHeight);

	_mainBuffer->SetAllPixels(glm::vec3(0, 0, 0));

	return true;
}


void GCP_Framework::SetAllPixels(glm::vec3 pixelColour)
{
	// sanity check that Init() has been called
	assert(_mainBuffer != nullptr);

	_mainBuffer->SetAllPixels(pixelColour);
}

void GCP_Framework::DrawPixel(glm::ivec2 pixelPosition, glm::vec3 pixelColour)
{
	// sanity check that Init() has been called
	assert(_mainBuffer != nullptr);

	_mainBuffer->DrawPixel(pixelPosition, pixelColour);
}

void GCP_Framework::ShowAndHold()
{
	// sanity check that Init() has been called
	assert(_mainBuffer != nullptr);

	// Example: prepare scene and camera (do this once)
	Raytracer raytracer;
	

	_mainBuffer->SetAllPixels(glm::vec3(0.0f, 0.0f, 0.0f));

	std::shared_ptr<Lambertian> mat1 = std::make_shared<Lambertian>(glm::vec3(0.5f, 0.5f, 0.3f));
	std::shared_ptr<Metal> mat2 = std::make_shared<Metal>(glm::vec3(0.9f, 0.5f, 0.5f), 0.1f);
	std::shared_ptr<Dielectric> mat3 = std::make_shared<Dielectric>(1.33f);
	
	std::shared_ptr<Lambertian> white = std::make_shared<Lambertian>(glm::vec3(0.8f, 0.8f, 0.8f));
	std::shared_ptr<Lambertian> red = std::make_shared<Lambertian>(glm::vec3(0.8f, 0.1f, 0.1f));
	std::shared_ptr<Lambertian> green = std::make_shared<Lambertian>(glm::vec3(0.1f, 0.8f, 0.1f));

	std::shared_ptr<Emissive> lightMat = std::make_shared<Emissive>(glm::vec3(15.0f, 15.0f, 15.0f));
	glm::ivec2 winSize(640, 480);

	glm::vec3 lookFrom = glm::vec3(278, 273, -800);
	glm::vec3 lookAt = glm::vec3(278, 273, 0);
	glm::vec3 vup = glm::vec3(0, 1, 0);
	float vfov = 40.0f;
	float aspectRatio = float(winSize.x) / float(winSize.y);

	Camera camera(lookFrom, lookAt, vup, vfov, aspectRatio, winSize, _mainBuffer);

	//Camera camera(winSize, _mainBuffer);
	Sphere* sphere1 = new Sphere(glm::vec3(375, 100, 300), 80.0f, glm::vec3(0.5f, 0.5f, 0.5f), mat1);
	raytracer.AddObject(sphere1);
	Sphere* sphere2 = new Sphere(glm::vec3(175, 100, 300), 80.0f, glm::vec3(1.0f, 0.0f, 0.0f), mat2);
	raytracer.AddObject(sphere2);
	Sphere* sphere3 = new Sphere(glm::vec3(555/2, 100, 100), 80.0f, glm::vec3(0.0f, 0.0f, 0.0f), mat3);
	raytracer.AddObject(sphere3);
	
	Plane* leftWall = new Plane(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f), green);
	raytracer.AddObject(leftWall);
	Plane* rightWall = new Plane(glm::vec3(555.0f, 0.0f, 0.0f), glm::vec3(-1.0f, 0.0f, 0.0f), red);
	raytracer.AddObject(rightWall);
	Plane* floor = new Plane(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), white);
	raytracer.AddObject(floor);
	Plane* ceiling = new Plane(glm::vec3(0.0f,555.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f), white);
	raytracer.AddObject(ceiling);
	Plane* backWall = new Plane(glm::vec3(0.0f, 0.0f, 555.0f), glm::vec3(0.0f, 0.0f, -1.0f), white);
	raytracer.AddObject(backWall);

	Sphere* light = new Sphere(glm::vec3(555/2, 540, 300.0f),60.0f, glm::vec3(0.0f, 0.0f, 0.0f), lightMat);
	raytracer.AddObject(light);

	//raytracer.SetLightPosition(glm::vec3(winSize.x / 2 , (winSize.y / 2)  , 200.0f));
	
	camera.RenderScene(raytracer);
	BilateralFilter* filter = new BilateralFilter();
		//}
		
	//}
	printf("done rendering\n");
	std::vector<glm::vec3> input(winSize.x * winSize.y);
	std::vector<glm::vec3> output(winSize.x * winSize.y);
	for(int y = 0; y < winSize.y; ++y)
	{
		for (int x = 0; x < winSize.x; ++x)
		{
			input[y * winSize.x + x] = _mainBuffer->GetPixel({ x,y });
		}
	}
	int numThreads = std::thread::hardware_concurrency();
	std::vector<std::thread> threads;
	std::atomic<int> linesDone = 0;
	int rowsPerThread = winSize.y / numThreads;
	for (int i = 0; i < numThreads; ++i) {
		int startY = i * rowsPerThread;
		int endY = (i == numThreads - 1) ? winSize.y : startY + rowsPerThread;

		threads.emplace_back(&BilateralFilter::FilterChunk, std::cref(input), std::ref(output), winSize.x, winSize.y, startY, endY, 3.0f, 0.12f, std::ref(linesDone));
	}

	while (linesDone < winSize.y) {
		int percent = int(100.0f * float(linesDone) / float(winSize.y));
		printf("Filtering: %d%% (%d/%d lines)\r", percent, linesDone.load(), winSize.y);
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	for (auto& t : threads) {
		t.join();
	}

	printf("done copying to cpu buffer\n");
	printf("applying bilateral filter\n");
	//BilateralFilter filter(input, output, winSize.x, winSize.y, 20.0f, 0.15f, _mainBuffer);
	printf("finished applying bilateral filter\n");
	for (int y = 0; y < winSize.y; ++y)
	{
		for (int x = 0; x < winSize.x; ++x)
		{
			_mainBuffer->DrawPixel({ x,y }, output[y * winSize.x + x]);
		}
	}
	
	// Upload the CPU framebuffer to the GPU and draw the textured full-screen quad
	_mainBuffer->UpdateGL();


	
	//filter = new BilateralFilter(winSize.x, winSize.y, 5, 12.0f, 0.1f, _mainBuffer);
	glActiveTexture(GL_TEXTURE0);
	_mainBuffer->BindGLTex();

	// Clear and draw once before entering the event loop
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	DrawVAOTris(_triangleVAO, 6, _shaderProgram);
	SDL_GL_SwapWindow(_SDLwindow);

	// Enter event loop (no per-pixel work in the event loop unless you also UpdateGL()/Draw again)
	bool go = true;
	while (go)
	{
		SDL_Event incomingEvent;
		while (SDL_PollEvent(&incomingEvent))
		{
			switch (incomingEvent.type)
			{
			case SDL_QUIT:
				go = false;
				break;
			}
		}

		// small sleep to avoid 100% CPU
		SDL_Delay((unsigned int)((1.0f / 50.0f) * 1000.0f));
	}

	// Cleanup
	SDL_GL_DeleteContext(_SDLglcontext);
	SDL_DestroyWindow(_SDLwindow);
	SDL_Quit();
}

GCP_Framework::~GCP_Framework()
{
	delete _mainBuffer;

	// TODO: currently doesn't clean up VAO or VBO
}

glm::vec3 Framebuffer::GetPixel(glm::ivec2 position) const
{
	position = glm::clamp(position, glm::ivec2(0), glm::ivec2(_width-1, _height-1));
	return _localBuffer[position.y * _width + position.x];
}
void Framebuffer::DrawPixel(glm::ivec2 position, glm::vec3 colour)
{
	position = glm::clamp(position, glm::ivec2(0), glm::ivec2(_width, _height));
	colour = glm::clamp(colour, 0.0f, 1.0f);

	// Store in local memory only, only send to OpenGL when we've got all pixel draw calls finished
	_localBuffer[position.y * _width + position.x] = colour;
}

void Framebuffer::SetAllPixels(glm::vec3 colour)
{
	colour = glm::clamp(colour, 0.0f, 1.0f);

	for (unsigned int i = 0; i < _width * _height; ++i)
	{
		_localBuffer[i] = colour;
	}
}



void Framebuffer::UpdateGL()
{
	// Send offline framebuffer to the OpenGL texture
	glBindTexture(GL_TEXTURE_2D, _glTexName);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, _width, _height, 0, GL_RGB, GL_FLOAT, _localBuffer);

}

void Framebuffer::BindGLTex()
{
	glBindTexture(GL_TEXTURE_2D, _glTexName);
}


void Framebuffer::GenLocalFramebuffer()
{
	_localBuffer = new glm::vec3[_width * _height];
}

void Framebuffer::GenGLFramebuffer()
{

	// Create OpenGL texture
	glGenTextures(1, &_glTexName);

	glBindTexture(GL_TEXTURE_2D, _glTexName);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	// By default, OpenGL mag filter is linear
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// By default, OpenGL min filter will use mipmaps
	// We therefore either need to tell it to use linear or generate a mipmap
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, _width, _height, 0, GL_RGB, GL_FLOAT, 0);

}
