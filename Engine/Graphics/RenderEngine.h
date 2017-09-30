#ifndef RENDERER_H
#define RENDERER_H

#include "../GameObject.h"
#include "Shader.h"

#include "../Core/Scene.h"
#include "../Core/SceneManager.h"

namespace Vault{ 
	class RenderEngine{
	public:
		static bool Initialize(const unsigned int screenWidth_, const unsigned int screenHeight_);
		static void Destroy();

		static void Render();

		static Camera* GetMainCamera();
		static void SetMainCamera(Camera* mainCamera_);	
	private:
		RenderEngine(float screenW, float screenH);
		~RenderEngine();

		static RenderEngine* instance;
		static Camera* mainCamera;	//not the best place for it but for now!!!!

		Shader* shader;
		void static SetClearColor(Vector3 color);
		void static ClearScreen();
		void static SetTexture(bool enabled);
		void static UnbindTexture();

		float screenWidth;
		float screenHeight;
	};
}

#endif //!RENDERER_H