#include "Camera.h"

#ifndef RENDERER_H
#define RENDERER_H
namespace Vault { 
	class Renderer {
	public:
		Camera* camera;

		Renderer(int SCREEN_WIDTH, int SCREEN_HEIGHT);
		~Renderer();
		bool Initialize();
		void Destroy();
		Camera GetCamera();
	private:

	};
}
#endif //!RENDERER_H