#include "Window.h"

#include "../Tools/Debug.h"

using namespace Vault;

//Initialize all variables
Window::Window(const std::string& name_, const unsigned int width_, const unsigned int height_) : name(name_), width(width_), height(height_), window(nullptr), glContext(){
	//Why the hell are you making a zero width/ zero height window?
	_ASSERT(width_ != 0);
	_ASSERT(height_ != 0);
}

//We use Destroy to clean up memory so we don't need to do anything here
Window::~Window(){
}

bool Window::Initialize(){
	//Initialize SDL
	if(SDL_Init(SDL_INIT_EVERYTHING) > 0){
		Debug::LogError("SDL could not be initialized! SDL Error: " + std::string(SDL_GetError()));
		return false;
	}

	//Create SDL Window
	window = SDL_CreateWindow(name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_OPENGL);
	if(window == nullptr){
		Debug::LogError("Window could not be created! SDL Error: " + std::string(SDL_GetError()));
		return false;
	}

	//Create the OpenGL context
	glContext = SDL_GL_CreateContext(window);
	//Setup OpenGL Attributes
	SetGLAttributes();

	//Initialize GLEW
	GLenum err = glewInit();
	if(err != GLEW_OK){
		Debug::LogError("GLEW could not be initialized! GLEW Error Code: " + std::to_string(err));
		//Have to do this because GLEW is dumb and can't just give you error strings as a string
		std::cout << "GLEW Error: " << glewGetErrorString(err) << std::endl;
		return false;
	}

	return true;
}

void Window::Destroy(){
	//The SDL/GL context depends on the window
	//So we destroy the context before the window
	SDL_GL_DeleteContext(glContext);

	//Destroy the Window
	if(window != nullptr){
		SDL_DestroyWindow(window);
		window = nullptr;
	}

	//Close the SDL Subsystem
	SDL_Quit();
}

void Window::UpdateWindow(){
	//Displays the current frame onto the Window
	SDL_GL_SwapWindow(window);
}

void Window::SetGLAttributes(){
	//Ignore deprecated functionality
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	//Set the OpenGL version to 3.3 (this covers most computers)
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	//Enable double buffering
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	//Set up the depth buffer
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 32);
}

SDL_Window* Window::GetWindow() const{
	return window;
}

const int Window::GetWidth() const{
	return width;
}

const int Window::GetHeight() const{
	return height;
}