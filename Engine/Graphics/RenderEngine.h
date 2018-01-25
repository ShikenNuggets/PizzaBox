#ifndef RENDER_ENGINE_H
#define RENDER_ENGINE_H

#include "../Core/Window.h"
#include "Shader.h"
#include "../Math/Vector4.h"

namespace Vault{ 
	class RenderEngine{
	public:
		static bool Initialize(const ScreenCoordinate& sc);
		static bool Initialize(const unsigned int screenWidth_, const unsigned int screenHeight_);
		static void Destroy();

		static void Render();

		static ScreenCoordinate ScreenSize();
		static void OnResize(const int, const int);
	private:
		//Delete unwanted compiler generated constructors, destructors and assignment operators
		RenderEngine() = delete;
		RenderEngine(const RenderEngine&) = delete;
		RenderEngine(RenderEngine&&) = delete;
		RenderEngine& operator=(const RenderEngine&) = delete;
		RenderEngine& operator=(RenderEngine&&) = delete;
		~RenderEngine() = delete;

		static Window* window;
		static Shader* shader;
		static ScreenCoordinate screenSize;

		static void ClearScreen();
		static void SetClearColor(Vector4 color);
	};
}

#endif //!RENDER_ENGINE_H