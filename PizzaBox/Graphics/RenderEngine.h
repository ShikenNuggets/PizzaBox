#ifndef RENDER_ENGINE_H
#define RENDER_ENGINE_H

#include "../Core/Window.h"
#include "Color.h"
//#include "Gaussian Blur/HorizontalBlur.h"
//#include "Gaussian Blur/VerticalBlur.h"
#include "FBO.h"

namespace PizzaBox{ 
	class RenderEngine{
	public:
		static bool Initialize(const ScreenCoordinate& sc);
		static bool Initialize(const unsigned int screenWidth_, const unsigned int screenHeight_);
		static void Destroy();

		static void Render();

		static ScreenCoordinate ScreenSize();
		static void OnResize(const int, const int);
		static bool GetWindowFullscreen();
		static void SetWindowFullscreen(bool fullscreen_);
	private:
		//Delete unwanted compiler generated constructors, destructors and assignment operators
		RenderEngine() = delete;
		RenderEngine(const RenderEngine&) = delete;
		RenderEngine(RenderEngine&&) = delete;
		RenderEngine& operator=(const RenderEngine&) = delete;
		RenderEngine& operator=(RenderEngine&&) = delete;
		~RenderEngine() = delete;

		static Window* window;
		static ScreenCoordinate screenSize;

		static void ClearScreen();
		static void SetClearColor(Color color);

		//static HorizontalBlur* horBlur;
		//static VerticalBlur* verBlur;

		static FBO* MSfbo;	//Multisampling FBO
		static FBO* fbo;	//Post-Processing FBO
	};
}

#endif //!RENDER_ENGINE_H