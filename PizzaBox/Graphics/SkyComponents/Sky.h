#ifndef SKY_H
#define SKY_H

#include "../Shader.h"
#include "../Camera.h"

namespace PizzaBox {
	class Sky {
	public:
		Sky() {}
		virtual ~Sky() {}

		virtual bool Initialize(float size, std::string shaderName) = 0;
		virtual void Destroy() = 0;

		virtual void Render(Camera* camera) = 0;

	protected:
		Shader* skyShader;
	};
}

#endif //!SKY_H