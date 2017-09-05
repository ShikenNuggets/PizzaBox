#include "Window.h"

#include <iostream>

using namespace Vault;

Window::Window(const std::string name_, const unsigned int width_, const unsigned int height_) : name(name_), width(width_), height(height_), window(nullptr), glContext(){
}

Window::~Window(){
}

bool Window::Initialize(){
	if(SDL_Init(SDL_INIT_EVERYTHING) > 0){
		std::cout << "Error: SDL could not be initialized! SDL Error: " << SDL_GetError() << std::endl;
		return false;
	}

	window = SDL_CreateWindow(name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_OPENGL);
	if(window == nullptr){
		std::cout << "Error: Window could not be created! SDL Error: " << SDL_GetError() << std::endl;
		return false;
	}

	glContext = SDL_GL_CreateContext(window);

	SetGLAttributes();

	GLenum err = glewInit();
	if(err != GLEW_OK){
		std::cout << "glewInit failed, aborting. Error: " << glewGetErrorString(err) << std::endl;
		return false;
	}

	glEnable(GL_DEPTH_TEST);

	return true;
}

void Window::Destroy(){
	//The SDL/GL context depends on the window
	//So we should destroy the context before the window
	SDL_GL_DeleteContext(glContext);

	if(window != nullptr){
		SDL_DestroyWindow(window);
		window = nullptr;
	}

	//Close the SDL Subsystem
	SDL_Quit();
}

void Window::UpdateWindow(){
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