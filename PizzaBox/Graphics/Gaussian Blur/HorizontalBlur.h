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

		void Update(unsigned int texture, int blurStrength);
		unsigned int GetTexture(); 
	private:
		unsigned int quadVAO, quadVBO;
		Shader *horizontalShader; 
		FBO* fbo;	

		void Start();
		void End();
		void CreateQuad();
	};
}
#endif //!HORIZONTAL_BLUR_H