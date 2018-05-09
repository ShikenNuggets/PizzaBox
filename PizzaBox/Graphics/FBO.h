#ifndef FRAME_BUFFER_OBJECT_H
#define FRAME_BUFFER_OBJECT_H

#include <glew.h>
#include "../Core/ScreenCoordinate.h"

namespace PizzaBox {
	class FBO {
	public:
		ScreenCoordinate screenSize;

		FBO();
		~FBO();

		bool Initialize(const ScreenCoordinate& sc);
		void Destroy();

		void Render();
		int GetColorTexture();
		void SetTexture(int texute);
	private:
		
		GLuint fbo, ColorBufferTexture, DepthBuffer;

		bool CheckFBOStatus();


	};
}
#endif //!FRAME_BUFFER_OBJECT_H