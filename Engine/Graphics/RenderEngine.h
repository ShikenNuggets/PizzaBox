#ifndef RENDERER_H
#define RENDERER_H

#include "../Object/GameObject.h"
#include "Shader.h"
#include "../Core/Window.h"
#include "../Core/SceneManager.h"
#include "../Graphics/Camera.h"

namespace Vault{ 
	class RenderEngine{
	public:
		static bool Initialize(const unsigned int screenWidth_, const unsigned int screenHeight_);
		static void Destroy();

		static void Render();
		static Vector2 GetSS();
		
	private:
		static Window* window;
		static Camera* mainCamera;	//not the best place for it but for now!!!!
		static Shader* shader;

		static void SetClearColor(Vector3 color);
		static void ClearScreen();
		static void SetTexture(bool enabled);
		static void UnbindTexture();

		static float screenWidth;
		static float screenHeight;
	};
}

#endif //!RENDERER_H