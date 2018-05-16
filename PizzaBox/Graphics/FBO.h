#ifndef FRAME_BUFFER_OBJECT_H
#define FRAME_BUFFER_OBJECT_H

#include <glew.h>
#include "../Core/ScreenCoordinate.h"

namespace PizzaBox {
	class FBO {
	public:
		ScreenCoordinate screenSize;
		GLuint frameBuffer, ColorBufferTexture, DepthBuffer;

		FBO(const ScreenCoordinate& sc);
		~FBO();

		void Destroy();

		void Render();
		void MSRender();
		
		unsigned int CreateFrameBuffer();

		unsigned int CreateTextureAttachment();

		unsigned int CreateDepthTextureAttachment();
		unsigned int CreateDepthBufferAttachment();

		unsigned int CreateMultisampledDepthBufferAttachment();
		unsigned int CreateMultisampledColorTextureAttachment();

		void BlitzFBO(FBO* mul);
		void UnBindFrameBuffer();

		void UpdateScreenSize(const ScreenCoordinate& sc);

		unsigned int GetTexture();

		bool CheckFBOStatus();
	private: 

	};
}
#endif //!FRAME_BUFFER_OBJECT_H