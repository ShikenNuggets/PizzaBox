#ifndef RENDER_ENGINE_H
#define RENDER_ENGINE_H

#include "../Core/Window.h"
#include "Color.h" 
#include "FBO/MultisampleFBO.h"
#include "FBO/MainFBO.h"

namespace PizzaBox{ 
	class RenderEngine{
	public:
		static bool Initialize();
		static void Destroy();

		static void Render();

		static ScreenCoordinate ScreenSize();
		static Color baseAmbient;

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
		 
		static MultisampleFBO* MSfbo;	//Multisampling FBO
		static MainFBO* fbo;	//Post-Processing FBO
	};
}

#endif //!RENDER_ENGINE_H