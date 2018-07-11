#ifndef LIGHT_SOURCE_H
#define LIGHT_SOURCE_H

#include "../../Object/Component.h"
#include "../../Object/GameObject.h"
#include "../../Math/Vector.h"
#include "../Color.h"

namespace PizzaBox {
	class LightSource : public Component {
		public:
			LightSource(float intensity_, Color lightColor_) :Component(), intensity(intensity_), lightColor(lightColor_), ambient(Color(0.3f, 0.3f, 0.3f)), diffuse(Color(0.8f, 0.8f, 0.8f)), specular(Color(1.0f, 1.0f, 1.0f)) {}
			virtual ~LightSource() {}
				
			virtual bool Initialize(GameObject* go_) = 0;
			virtual void Destroy() = 0;
				
			virtual void HandleLight(class Shader* shader, int id) = 0;
		protected:  
			Color ambient, diffuse, specular; 
			float intensity;
			Color lightColor;
	}; 
}
#endif // !LIGHT_SOURCE_H