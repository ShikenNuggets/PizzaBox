#ifndef VERTICAL_BLUR_H
#define VERTICAL_BLUR_H

#include "../Shader.h"
#include "../FBO.h"

namespace PizzaBox {
	class VerticalBlur {
	public:
		VerticalBlur(std::string shaderName);
		~VerticalBlur();

		bool Initialize();
		void Destroy();

		void Update(unsigned int texture, int blurStrength);
		unsigned int GetTexture(); 
		void ScreenSizeUpdate();
	private: 
		Shader *verticalShader; 
		FBO* fbo;	 
		std::string shaderName;
	}; 
} 
#endif //!VERTICAL_BLUR_H