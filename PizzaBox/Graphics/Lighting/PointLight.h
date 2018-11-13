#ifndef POINT_LIGHT_H
#define POINT_LIGHT_H


#include "LightSource.h"

namespace PizzaBox {
	class PointLight : public LightSource {
	public:
		PointLight(float intensity_ = 1.0f, Color lightColor_ = Color::White);
		~PointLight();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void HandleLight(class Shader* shader, int id) override;
	private:
		float constant;
		float linear;
		float quadratic;
	};
}
#endif // !POINT_LIGHT_H