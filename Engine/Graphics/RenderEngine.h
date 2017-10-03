#ifndef RENDERER_H
#define RENDERER_H

#include "../Object/GameObject.h"
#include "Shader.h"
#include "../Graphics/Camera.h"
#include "../Core/SceneManager.h"

namespace Vault{ 
	class RenderEngine{
	public:
		RenderEngine(float screenW, float screenH);
		~RenderEngine();
		bool Initialize();
		void Destroy();

		void Render();

		static Camera* GetMainCamera();
		static void SetMainCamera(Camera* mainCamera_);	
	private:
		static Camera* mainCamera;	//not the best place for it but for now!!!!

		Shader* shader;
		void static SetClearColor(Vector3 color);
		void static ClearScreen();
		void static SetTexture(bool enabled);
		void static UnbindTexture();

		float screenWidth;
		float screenHight;
	};
}

#endif //!RENDERER_H