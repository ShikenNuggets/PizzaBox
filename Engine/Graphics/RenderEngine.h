#ifndef RENDERER_H
#define RENDERER_H

#include "../GameObject.h"
#include "Shader.h"

#include "../Core/Scene.h"
#include "../Core/SceneManager.h"

namespace Vault{ 
	class RenderEngine{
	public:
		RenderEngine();
		~RenderEngine();
		bool Initialize();
		void Destroy();

		void Render();

		Camera GetMainCamera();
		void SetMainCamera(Camera mainCamera_);	
	private:
		Camera mainCamera;	//not the best place for it but for now!!!!

		Shader* shader;
		void static SetClearColor(Vector3 color);
		void static ClearScreen();
		void static SetTexture(bool enabled);
		void static UnbindTexture();
	};
}

#endif //!RENDERER_H