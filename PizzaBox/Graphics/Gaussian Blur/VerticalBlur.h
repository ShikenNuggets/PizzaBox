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

		void Update(unsigned int texture, int blurStrength);
		unsigned int GetTexture(); 
	private: 
		Shader *verticalShader; 
		FBO* fbo;	 
	}; 
} 
#endif //!VERTICAL_BLUR_H