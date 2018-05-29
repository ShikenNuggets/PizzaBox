#ifndef HORIZONTAL_BLUR_H
#define HORIZONTAL_BLUR_H

#include "../Shader.h"
#include "../FBO.h"

namespace PizzaBox {
	class HorizontalBlur {
	public:
		HorizontalBlur(std::string shaderName);
		~HorizontalBlur();

		bool Initialize();
		void Destroy();

		void Update(unsigned int texture, int blurStrength);
		unsigned int GetTexture(); 
		void ScreenSizeUpdate();
	private: 
		Shader *horizontalShader; 
		FBO* fbo;	 
		std::string shaderName;
	};
}
#endif //!HORIZONTAL_BLUR_H