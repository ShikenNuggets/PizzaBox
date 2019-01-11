#ifndef POINT_LIGHT_H
#define POINT_LIGHT_H

#include "LightSource.h"

namespace PizzaBox{
	class PointLight : public LightSource{
	public:
		PointLight(float intensity_ = 1.0f, Color lightColor_ = Color::White);
		~PointLight();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		[[deprecated("HandleLight is deprecated. Use Shader::BindPointLight instead")]] void HandleLight(class Shader* shader, int id) override;

		inline float GetConstant() const{ return constant; }
		inline float GetLinear() const{ return linear; }
		inline float GetQuadratic() const{ return quadratic; }

		inline void SetConstant(float constant_){ constant = constant_; }
		inline void SetLinear(float linear_){ linear = linear_; }
		inline void SetQuadratic(float quadratic_){ quadratic = quadratic_; }
		void SetDistance(float distance_);
	
	private:
		float constant;
		float linear;
		float quadratic;
	};
}

#endif //!POINT_LIGHT_H