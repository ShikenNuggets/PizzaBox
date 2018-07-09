#ifndef LIGHT_SOURCE_H
#define LIGHT_SOURCE_H

#include "../../Object/Component.h"
#include "../../Math/Vector.h"
#include "../Color.h"

namespace PizzaBox {
	enum class LightType {
		Directional,
		Point,
		Spot 
	};

	class LightSource : public Component {
		public:
			LightSource(const LightType lightType_);
			~LightSource();
				
			bool Initialize(GameObject* go_) override;
			void Destroy() override;
				
			void SetParameters(Color ambient_, Color diffuse_, Color specular_);
			void SetPointFloats(float constant_, float linear_, float quadratic_);
			void HandleLight(class Shader* shader, int id);
		private:
			LightType lightType;
			//Later changed to colors when figured out how to
			Color ambient;
			Color diffuse;
			Color specular;
			//Point Light
			float constant;
			float linear;
			float quadratic; 
	}; 
}
#endif // !LIGHT_SOURCE_H