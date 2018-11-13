#include "WaterMaterial.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/Time.h"
#include "../../Tools/Random.h"
#include "../../Math/Math.h"

using namespace PizzaBox;																																																																											  						
																																																											
WaterMaterial::WaterMaterial(const std::string diffMap_, const std::string specMap_, const std::string normalMap_, float shiny_,  float waterHeight_, int waveAmount_, float amplitude_, float waveLength_, float speed_) : MeshMaterial("WaterShader"), diffuseMapName(diffMap_), specularMapName(specMap_),specularMap(nullptr), diffuseMap(nullptr), normalMapName(normalMap_), normalMap(nullptr), shininess(shiny_),  waterHeight(waterHeight_), waveAmount(waveAmount_), time(0.0f){
	_ASSERT(!diffuseMapName.empty());

#ifdef _DEBUG
	if(waveAmount > 4){
		Debug::LogWarning("Do not instatiate wave amount higher then 4, defaulting to 4");
		waveAmount = 4;
	}else if (waveAmount < 1){
		Debug::LogWarning("Do not instatiate wave amount lower then 1, defaulting to 1");
		waveAmount = 1;
	}
#endif //_DEBUG

	if(specMap_.empty()){
		specularMapName = diffuseMapName;
	}else{
		specularMapName = specMap_;
	}

	if(normalMap_.empty()){
		normalMapName = diffuseMapName;
	}else{
		normalMapName = normalMap_;
	}

	//Temporarily store the initial values in the list
	amplitudeList.push_back(amplitude_);
	speedList.push_back(speed_);
	waveLengthList.push_back(waveLength_);
	directionList.push_back(Vector3(0.0f, 0.0f, 0.0f));
}

WaterMaterial::~WaterMaterial(){
}

bool WaterMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	diffuseMap = ResourceManager::LoadResource<Texture>(diffuseMapName);
	if(diffuseMap == nullptr){
		Debug::LogError(diffuseMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	specularMap = ResourceManager::LoadResource<Texture>(specularMapName);
	if(specularMap == nullptr){
		Debug::LogError(specularMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	normalMap = ResourceManager::LoadResource<Texture>(normalMapName);
	if(normalMap == nullptr){
		Debug::LogError(normalMapName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	//Grab the initial values that we stored in the list and put them into temporary variables
	float amplitude = amplitudeList.front();
	float speed = speedList.front();
	float waveLength = waveLengthList.front();
	Vector3 direction = directionList.front();
	
	//Empty out our lists and reserve the relevant size
	amplitudeList.clear();
	amplitudeList.reserve(4);
	speedList.clear();
	speedList.reserve(4);
	waveLengthList.clear();
	waveLengthList.reserve(4);
	directionList.clear();
	directionList.reserve(4);

	for(unsigned int i = 0; i < 4; i++){
		//amplitude of wave height
		amplitude /= (i + 1);
		//the distance between waves
		waveLength *= Math::PI() / (i + 1);
		//speed of the waves
		speed += 2 * i;
		float min = -Math::PI() / 3;
		float max = Math::PI() / 3;

		float angle = Random::Range(min, max);
		direction = Vector3(cos(angle), 0, sin(angle));
	
		amplitudeList.push_back(amplitude);
		waveLengthList.push_back(waveLength);
		speedList.push_back(speed);
		directionList.push_back(direction);
	}

	return true;
}

void WaterMaterial::Destroy(){
	if(diffuseMap != nullptr){
		ResourceManager::UnloadResource(diffuseMapName);
		diffuseMap = nullptr;
	}

	if(specularMap != nullptr){
		ResourceManager::UnloadResource(specularMapName);
		specularMap = nullptr;
	}

	if(normalMap != nullptr){
		ResourceManager::UnloadResource(normalMapName);
		normalMap = nullptr;
	}

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void WaterMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights, const std::vector<PointLight*>& pointLights, const std::vector<SpotLight*>& spotLights) const{
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindMatrix3("normalMatrix", Matrix3(model_));
	shader->BindFloat("time", time);

	for(unsigned int i = 0; i < amplitudeList.size(); i++){
		shader->BindFloat(("amplitude[" + std::to_string(i) + "]").c_str(), amplitudeList[i]);
		shader->BindFloat(("waveLength[" + std::to_string(i) + "]").c_str(), waveLengthList[i]);
		shader->BindFloat(("speed[" + std::to_string(i) + "]").c_str(), speedList[i]);
		shader->BindVector3(("direction[" + std::to_string(i) + "]").c_str(), directionList[i]);
	}

	shader->BindFloat("waterHeight", waterHeight);
	shader->BindInt("waveAmount", waveAmount);

	//Light
	shader->BindColor("BaseAmbient", RenderEngine::baseAmbient);	//Base Lighting on all Object so they appear 

	//Handles Point lighting
	for(unsigned int i = 0; i < pointLights.size(); i++){
		pointLights[i]->HandleLight(shader, i);
	}
	shader->BindInt("NumPntLight", static_cast<int>(pointLights.size()));

	//Handles Directional lighting
	for(unsigned int i = 0; i < dirLights.size(); i++){
		dirLights[i]->HandleLight(shader, i);
	}
	shader->BindInt("NumDirLight", static_cast<int>(dirLights.size()));

	//Handles Spot lighting
	for(unsigned int i = 0; i < spotLights.size(); i++){
		spotLights[i]->HandleLight(shader, i);
	}
	shader->BindInt("NumSPLight", static_cast<int>(spotLights.size()));

	//Material
	shader->BindFloat("material.shininess", shininess);
	//Texture
	shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
	shader->BindTexture(GL_TEXTURE1, specularMap->TextureID());
	shader->BindTexture(GL_TEXTURE2, normalMap->TextureID());
	shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());
}

void WaterMaterial::Update(){
	time += Time::RealDeltaTime();
}