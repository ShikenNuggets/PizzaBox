#ifndef SKY_H
#define SKY_H

#include "../Shader.h"
#include "../Camera.h"

namespace PizzaBox {
	class Sky {
	public:
		Sky() : rotate(0.0f), rotateSpeed(0.0f) {}
		virtual ~Sky() {}

		virtual bool Initialize(float size, std::string shaderName) = 0;
		virtual void Destroy() = 0;

		virtual void Render(Camera* camera) = 0;

		inline void EnableRotation(bool doesRotate, float speed = 1.0f) {
			if (!doesRotate) {
				rotateSpeed = 0.0f;
			}
			else {
				rotateSpeed = speed;
			}
		}

	protected:
		Shader* skyShader;
		float rotate;
		float rotateSpeed;
	};
}

#endif //!SKY_H