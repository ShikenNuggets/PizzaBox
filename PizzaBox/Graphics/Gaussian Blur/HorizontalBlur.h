#ifndef HORIZONTAL_BLUR_H
#define HORIZONTAL_BLUR_H

#include "../Shader.h"
#include "../FBO.h"

namespace PizzaBox {
	class HorizontalBlur {
	public:
		HorizontalBlur(ScreenCoordinate& sc);
		~HorizontalBlur();

		void Update(int texture);
		int GetTexture();
	private:
		Shader *horizontalShader;
		FBO* horizontalfbo;
	};
}
#endif //!HORIZONTAL_BLUR_H