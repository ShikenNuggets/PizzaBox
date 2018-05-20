#ifndef HORIZONTAL_BLUR_H
#define HORIZONTAL_BLUR_H

#include "../Shader.h"
#include "../FBO.h"

namespace PizzaBox {
	class HorizontalBlur {
	public:
		HorizontalBlur();
		~HorizontalBlur();

		bool Initialize();

		void Update(unsigned int texture); 
	private:
		Shader *horizontalShader; 
	};
}
#endif //!HORIZONTAL_BLUR_H