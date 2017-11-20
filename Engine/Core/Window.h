#ifndef WINDOW_H
#define WINDOW_H

#include <string>

#include <SDL.h>
#include <glew.h>

namespace Vault{
	class Window{
	public:
		Window(const std::string& name_ = "Vault Engine", const unsigned int width_ = 800, const unsigned int height_ = 600);
		~Window();

		bool Initialize();
		void Destroy();

		void UpdateWindow();
		SDL_Window* GetWindow() const;
		const int GetWidth() const;
		const int GetHeight() const;
	private:
		std::string name;
		unsigned int width;
		unsigned int height;

		SDL_Window* window;
		SDL_GLContext glContext;
		
		void SetGLAttributes();
	};
}

#endif //!WINDOW_H