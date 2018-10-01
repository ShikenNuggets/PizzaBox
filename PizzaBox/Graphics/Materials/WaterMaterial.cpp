#include "WaterMaterial.h"
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/Time.h"
#include "../../Tools/Random.h"

using namespace PizzaBox;																																																																											  						
																																																											
WaterMaterial::WaterMaterial(const std::string diffMap_, const std::string specMap_, const std::string normalMap_, const float shiny_, const float waterHeight_, const int waveAmount_, const float amplitude_, const float waveLength_, const float speed_) : MeshMaterial("WaterShader"), diffuseMapName(diffMap_), specularMapName(specMap_),specularMap(nullptr), diffuseMap(nullptr), normalMapName(normalMap_), normalMap(nullptr), shininess(shiny_),  waterHeight(waterHeight_), waveAmount(waveAmount_), waveLength(waveLength_),  amplitude(amplitude_), speed(speed_), direction(Vector3(0.0f,0.0f,0.0f)), time(0.0f) {
	_ASSERT(!diffuseMapName.empty());

#ifdef _DEBUG
	if (waveAmount > 4)
	{
		Debug::LogWarning("Do not instatiate wave amount higher then 4, Defaulting to 4");
		waveAmount = 4;
	}
	if (waveAmount < 1)
	{
		Debug::LogWarning("Do not instatiate wave amount lower then 1, Defaulting to 4");
		waveAmount = 4;
	}

#endif // _DEBUG


	if (specMap_.empty()) {
		specularMapName = diffuseMapName;
	}
	else {
		specularMapName = specMap_;
	}
	if (normalMap_.empty()) {
		normalMapName = diffuseMapName;
	}
	else {
		normalMapName = normalMap_;
	}
}

WaterMaterial::~WaterMaterial() {}

bool WaterMaterial::Initialize() {
		shader = ResourceManager::LoadResource<Shader>(shaderName);


		shader = ResourceManager::LoadResource<Shader>(shaderName);
		if (shader == nullptr) {
			Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
			return false;
		}

		diffuseMap = ResourceManager::LoadResource<Texture>(diffuseMapName);
		if (diffuseMap == nullptr) {
			Debug::LogError(diffuseMapName + " could not be loaded!", __FILE__, __LINE__);
			return false;
		}

		specularMap = ResourceManager::LoadResource<Texture>(specularMapName);
		if (specularMap == nullptr) {
			Debug::LogError(specularMapName + " could not be loaded!", __FILE__, __LINE__);
			return false;
		}

		normalMap = ResourceManager::LoadResource<Texture>(normalMapName);
		if (normalMap == nullptr) {
			Debug::LogError(normalMapName + " could not be loaded!", __FILE__, __LINE__);
			return false;
		}


		shader->Use();
		diffuseMap = ResourceManager::LoadResource<Texture>(diffuseMapName);
		if (diffuseMap == nullptr) {
			Debug::LogError(diffuseMapName + " could not be loaded!", __FILE__, __LINE__);
			return false;
		}
		//this is a brute force kinda way of handling it but for right now it will do
		for (int i = 0; i < 4; ++i) {
			//amplitude of wave height
			amplitude /=(i + 1);
			//the distance between waves
			waveLength *=M_PI / (i + 1);
			//speed of the waves
			speed +=2 * i;

			shader->BindFloat(("amplitude[" + std::to_string(i) + "]").c_str(), amplitude);
			shader->BindFloat(("waveLength[" + std::to_string(i) + "]").c_str(), waveLength);
			shader->BindFloat(("speed[" + std::to_string(i) + "]").c_str(), speed);

			float min = -M_PI / 3;
			float max = M_PI / 3;

			float angle = Random::Range(min, max);
			direction = Vector3(cos(angle), 0, sin(angle));
			shader->BindVector3(("direction[" + std::to_string(i) + "]").c_str(), direction);
		}

		shader->BindFloat("waterHeight", waterHeight);
		shader->BindInt("waveAmount", waveAmount);

		return true;
}

	void WaterMaterial::Destroy() { 

		if (diffuseMap != nullptr) {
			ResourceManager::UnloadResource(diffuseMapName);
			diffuseMap = nullptr;
		}

		if (specularMap != nullptr) {
			ResourceManager::UnloadResource(specularMapName);
			specularMap = nullptr;
		}

		if (normalMap != nullptr) {
			ResourceManager::UnloadResource(normalMapName);
			normalMap = nullptr;
		}

		if (shader != nullptr) {
			ResourceManager::UnloadResource(shaderName);
			shader = nullptr;
		}

	}

	void WaterMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PntLight, const std::vector <SpotLight*>& StLight) const {
		shader->Use();

		shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
		shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
		shader->BindMatrix4("modelMatrix", model_);
		shader->BindMatrix3("normalMatrix", Matrix3(model_));
		shader->BindFloat("time", time);

		//Light
		shader->BindColor("BaseAmbient", RenderEngine::baseAmbient);						//Base Lighting on all Object so they appear 
			//Handles Point lighting
		int PntLightCounter = 0;
		for (PointLight* light : PntLight) {
			light->HandleLight(shader, PntLightCounter);
			PntLightCounter++;
		}
		shader->BindInt("NumPntLight", PntLightCounter);
		//Handles Directional lighting
		int DirLightCounter = 0;
		for (DirectionalLight* light : DirLight) {
			light->HandleLight(shader, DirLightCounter);
			DirLightCounter++;
		}
		shader->BindInt("NumDirLight", DirLightCounter);
		//Handles Spot lighting
		int STLightCounter = 0;
		for (SpotLight* light : StLight) {
			light->HandleLight(shader, STLightCounter);
			STLightCounter++;
		}
		shader->BindInt("NumSPLight", STLightCounter);

		//Material
		shader->BindFloat("material.shininess", shininess);
		//Texture
		shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
		shader->BindTexture(GL_TEXTURE1, specularMap->TextureID());
		shader->BindTexture(GL_TEXTURE2, normalMap->TextureID());
		shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());



	}

	void WaterMaterial::PossibleUpdate() {

			time += Time::RealDeltaTime();
	
	}