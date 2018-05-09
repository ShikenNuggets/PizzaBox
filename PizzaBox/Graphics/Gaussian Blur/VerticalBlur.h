#ifndef VERTICAL_BLUR_H
#define VERTICAL_BLUR_H

#include "../Shader.h"
#include "../FBO.h"

namespace PizzaBox {
	class VerticalBlur {
	public:
		VerticalBlur(ScreenCoordinate& sc);
		~VerticalBlur();

		void Update(int texture);
		int GetTexture();
	private:
		Shader *verticalShader;
		FBO* verticalfbo;
	}; 
} 
#endif //!VERTICAL_BLUR_H