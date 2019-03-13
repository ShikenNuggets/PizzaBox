#ifndef WATER_MATERIAL_H
#define WATER_MATERIAL_H

#include "MeshMaterial.h"
#include "Graphics/Texture.h"
#include "Math/Math.h"

namespace PizzaBox{
	class WaterMaterial : public MeshMaterial{
	public:
		WaterMaterial(const std::string& diffMap_, const std::string& specMap_ = "", const std::string& normalMap_ = "", float shiny_ = 32.0f, float textureScale_ = 1.0f, float waterHeight_ = 0.0f, int waveAmount_ = 4,  float amplitude_ = 1.0f,  float waveLength_ = 12.0f, float speed_ = 1.0f);
		virtual ~WaterMaterial() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Update() override;
		virtual void Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights, const std::vector<PointLight*>& pointLights, const std::vector<SpotLight*>& spotLights) const;
	
		inline float GetTextureScale(){ return textureScale; }
		inline void SetTextureScale(float scale_){ textureScale = scale_; }

		inline float GetTransparency(){ return transparency; }
		inline void SetTransparency(const float transparency_) { transparency = Math::Clamp(0.0f, 1.0f, transparency_); }

		inline void SetFlowDirection(const Vector2& flow_){ flowDirection = flow_.Normalized(); }

		void SetWaveParamaters(const Vector4& waveLengthList_ = Vector4(12.0f, 12.0f, 12.0f, 12.0f), const Vector4& amplitudeList_ = Vector4(0.4f, 0.4f, 0.4f, 0.4f), const Vector4& speedList_ = Vector4(0.5225f, 0.555f, 0.5425f, 0.25550f), const Vector3& waveDirection1_ = Vector3(-5.0f, 1.51f, 0.0f) , const Vector3& waveDirection2_ = Vector3(12.0f, -4.58f, 0.0f) , const Vector3& waveDirection3_ = Vector3(-12.0f, 4.52f, 0.0f), const Vector3& waveDirection4_ = Vector3(-12.50f, 5.58f, 0.0f));
	
	private:
		float waterHeight;
		int waveAmount;
		float time;
		std::string diffuseMapName;
		std::string specularMapName;
		std::string normalMapName;
		Texture* diffuseMap;
		Texture* specularMap;
		Texture* normalMap;
		float shininess;
		float textureScale;
		float transparency;
		std::vector<float> amplitudeList;
		std::vector<float> speedList;
		std::vector<float> waveLengthList;
		std::vector<Vector3> directionList;
		Vector2 flowDirection;
		Uniform* projectionMatrixID;
		Uniform* viewMatrixID;
		Uniform* modelMatrixID;
		Uniform* normalMatrixID;
		Uniform* timeID; 
		Uniform* flowDirectionID;
		Uniform* waterHeightID;
		Uniform* waveAmountID;
		Uniform* baseAmbientID;
		Uniform* pointLightCountID;
		Uniform* dirLightCountID;
		Uniform* spotLightCountID;
		Uniform* materialShininessID;
		Uniform* viewPosID;
		Uniform* resizeTextureID;
		Uniform* transparencyID;
		Uniform* fogColorID;
		Uniform* fogDensityID;
		Uniform* fogGradientID;

		std::vector<Uniform*> amplitudeIDs;
		std::vector<Uniform*> waveLengthIDs;
		std::vector<Uniform*> speedIDs;
		std::vector<Uniform*> directionIDs;

		virtual void SetupUniforms() override;
		virtual void CleanupUniforms() override;
	};
}

#endif //!WATER_MATERIAl_H

/**

SEAN NOTES

Feel free to ask me more about the water shader if you find any issues however here is a basic run down of the shader

The shader essentially does all of its calculations within the Water shader Vert. It will calculate and apply the math to its polygons meaning that
the lower the poly object the less it has to work with. making the object look wonky I made a Water mesh as a way to circumvent this so you wont have to worry about it in the future

Ill try to write up a more detailed description of what the shader does in the future

When constructing or creating water the best values to set them are default however if you want to mess around with water another decent combination is
																					  
																					
water->AddComponent(new PizzaBox::MeshRender("WaterMesh", new PizzaBox::WaterMaterial("WaterTexture","","",32.0f,0.0f,4,1.0f,24.0f,10.0f)));

For what each variable does
	
	-Water height will add in an additional height to the water in terms of its position.(This is if you want to add any more height to the object or make the water increase height over time)

	-Wave Length will calculate how large the wave is and the distance between waves. The larger the wave length the larger the distance and vise versa

	-Wave Amount will calculate the amount of waves the water will have

	-speed will calculate how fast the waves are moving

	-amplitude will calculate the waves amplitude so the larger the amplitude the larger the indivuduals waves height
	
	-dont worry about messing around with time as it is just using normal time

	Normal mapping and specular mapping doesnt do anything atm so just leave them blank.
	
	a feature brought over from textured material is setting how shiny you want the water to be but yea
	

	ADDING IN WAVE PARAMETER SET FUNCTION

TODO LIST
-ADD NORMAL MAPPING TO WATER



	FEEL FREE TO DELETE THIS WHEN NEEDED
*/