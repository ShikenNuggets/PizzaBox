#ifndef SHADOW_FBO_H
#define SHADOW_FBO_H


#include "BaseFBO.h"


namespace PizzaBox {
	class ShadowFBO : public BaseFBO {

	public:

		
		ShadowFBO(const ScreenCoordinate& screenSize_);
		virtual ~ShadowFBO() override;
		
		
		virtual ~ShadowFBO() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;



		GLuint GetDepthTexture() {
			return depthMap;
		}

		GLuint GetDepthBuffer() {
			return depthBuffer;
		}

	protected:
		GLuint depthMap;
		GLuint depthBuffer;
	};

}
#endif //!SHADOW_FBO_H