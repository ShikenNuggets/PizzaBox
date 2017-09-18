#ifndef RENDERER_H
#define RENDERER_H

#include "../GameObject.h"

namespace Vault{ 
	class RenderEngine{
	public:
		RenderEngine();
		~RenderEngine();
		bool Initialize();
		void Destroy();

		void Render(GameObject* object);

		Camera GetMainCamera();
		void SetMainCamera(Camera mainCamera_);	
	private:
		Camera mainCamera;	//not the best place for it but for now!!!!
		GameObject* object;

		void static SetClearColor(Vector3 color);
		void static ClearScreen();
		void static SetTexture(bool enabled);
		void static UnbindTexture();
	};
}

#endif //!RENDERER_H