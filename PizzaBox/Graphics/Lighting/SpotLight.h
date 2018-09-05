#ifndef SPOT_LIGHT_H
#define SPOT_LIGHT_H
 
#include "LightSource.h"

namespace PizzaBox {
	class SpotLight : public LightSource {
	public:
		SpotLight(float intensity_ = 1.0f, Color lightColor_ = Color::White);
		~SpotLight();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void HandleLight(class Shader* shader, int id) override;
	private:
		float cutOff;
		float outerCutOff;

		float constant;
		float linear;
		float quadratic; 
	};
}
#endif // !SPOT_LIGHT_H