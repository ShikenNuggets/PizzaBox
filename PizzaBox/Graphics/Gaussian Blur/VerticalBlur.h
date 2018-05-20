#ifndef VERTICAL_BLUR_H
#define VERTICAL_BLUR_H

#include "../Shader.h"
#include "../FBO.h"

namespace PizzaBox {
	class VerticalBlur {
	public:
		VerticalBlur();
		~VerticalBlur();

		bool Initialize();

		void Update(unsigned int texture); 
	private:
		Shader *verticalShader; 
	}; 
} 
#endif //!VERTICAL_BLUR_H