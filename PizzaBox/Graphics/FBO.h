#ifndef FRAME_BUFFER_OBJECT_H
#define FRAME_BUFFER_OBJECT_H

#include <glew.h>
#include "../Core/ScreenCoordinate.h"

namespace PizzaBox {
	class FBO {
	public:
		ScreenCoordinate screenSize;
		GLuint frameBuffer, ColorBuffer, DepthBuffer, ColorTexture, DepthTexture;

		FBO(const ScreenCoordinate& sc);
		~FBO();

		void Destroy();

		void Render();
		void BindMultiSampledBuffer();

		//Create the FBO
		unsigned int CreateFrameBuffer();
		//Create a texture
		unsigned int CreateColorTextureAttachment(); 
		unsigned int CreateDepthTextureAttachment();
		unsigned int CreateMultisampledColorTextureAttachment();
		//Create a render buffer
		unsigned int CreateDepthBufferAttachment();
		//Create multi-sampled Buffers
		unsigned int CreateMultisampledDepthBufferAttachment();
		unsigned int CreateMultisampledColorBufferAttachment();

		void ResolveToFBO(FBO* mul);
		void ResolveToScreen();
		void UnBindFrameBuffer();

		void UpdateScreenSize(const ScreenCoordinate& sc);

		unsigned int GetColorTexture();
		unsigned int GetDepthTexture();

		bool CheckFBOStatus();
	private: 

	};
}
#endif //!FRAME_BUFFER_OBJECT_H