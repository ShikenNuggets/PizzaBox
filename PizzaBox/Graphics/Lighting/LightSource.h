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

			inline Color GetAmbient() const{ return ambient; }
			inline Color GetDiffuse() const{ return diffuse; }
			inline Color GetSpecular() const{ return specular; }
			inline float GetIntensity() const{ return intensity; }
			inline Color GetColor() const{ return lightColor; }

			inline void SetAmbient(const Color& c_){ ambient = c_; }
			inline void SetDiffuse(const Color& c_){ diffuse = c_; }
			inline void SetSpecular(const Color& c_){ specular = c_; }
			inline void SetIntensity(float i_){ intensity = i_; }
			inline void SetColor(const Color& c_){ lightColor = c_; }

		protected:  
			Color ambient, diffuse, specular; 
			float intensity;
			Color lightColor;
	}; 
}
#endif // !LIGHT_SOURCE_H