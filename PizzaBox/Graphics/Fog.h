#ifndef FOG_H
#define FOG_H

#include "Color.h"

namespace PizzaBox{
	class Fog{
	public:
		Fog(Color colour_ = Color(0.5444f, 0.62f, 0.69f), float density_ = 0.0f, float gradient_ = 5.0f, float waterDensity_ = 0.0f, float waterGradient_ = 5.0f)
			: fogColor(colour_), fogDensity(density_), fogGradient(gradient_), waterFogDensity(waterDensity_), waterFogGradient(waterGradient_){}
		~Fog(){}

		inline Color GetFogColor(){ return fogColor; }
		inline float GetFogDensity(){ return fogDensity; }
		inline float GetFogGradient(){ return fogGradient; }
		inline float GetWaterFogDensity(){ return waterFogDensity; }
		inline float GetWaterFogGradient(){ return waterFogGradient; }

		inline void SetFogColor(const Color& fogColor_){ fogColor = fogColor_; }
		inline void SetFogDensity(float density_){ fogDensity = density_; }
		inline void SetFogGradient(float gradient_){ fogGradient = gradient_; }
		inline void SetWaterFogDensity(float waterDensity_){ waterFogDensity = waterDensity_; }
		inline void SetWaterFogGradient(float waterGradient_){ waterFogGradient = waterGradient_; }
	private:
		Color fogColor;
		float fogDensity;
		float fogGradient;
		float waterFogDensity;
		float waterFogGradient;
	};
}

#endif //!FOG_H