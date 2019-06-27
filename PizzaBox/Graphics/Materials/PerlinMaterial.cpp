#include "PerlinMaterial.h"

#include "Core/Time.h"
#include "Graphics/RenderEngine.h"
#include "Resource/ResourceManager.h"
#include "Math/Noise.h"

using namespace PizzaBox;

PerlinMaterial::PerlinMaterial(const std::string& diffMap_, const std::string& specMap_, const std::string& normalMap_, float shiny_, float speedMult_, float offsetMult_, bool textureIsMoving_) 
	: MeshMaterial("PerlinShader"), diffuseMapName(diffMap_), specularMapName(specMap_), specularMap(nullptr), diffuseMap(nullptr), normalMapName(normalMap_), normalMap(nullptr), shininess(shiny_), 
	speedMult(speedMult_), offsetMult(offsetMult_), textureIsMoving(textureIsMoving_), time(0.0f), textureScale(1.0f), noiseTexture(0){
	_ASSERT(!diffuseMapName.empty());

#ifdef _DEBUG
	if(offsetMult == 0.0f){
		Debug::LogWarning("Do not instatiate offsetMult to zero, defaulting to 25");
		offsetMult = 25.0f;
	}

	if(speedMult == 0.0f){
		Debug::LogWarning("Do not instatiate speedMult to zero, defaulting to 5");
		speedMult = 5.0f;
	}
#endif //_DEBUG


	if(specMap_.empty()){
		specularMapName = diffuseMapName;
	}

	if(normalMap_.empty()){
		normalMapName = diffuseMapName;
	}
}

PerlinMaterial::~PerlinMaterial(){
}

bool PerlinMaterial::Initialize(){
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

	noiseTexture = Noise::CreateNoise3D();

	return true;
}

void PerlinMaterial::Destroy(){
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

void PerlinMaterial::Update(){
	time += Time::DeltaTime();
}

void PerlinMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights, const std::vector<PointLight*>& pointLights, const std::vector<SpotLight*>& spotLights) const{
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindMatrix3("normalMatrix", Matrix3(model_));
	shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());

	//Light
	shader->BindColor("baseAmbient", RenderEngine::baseAmbient);
	
	//Directional Lights
	for(unsigned int i = 0; i < dirLights.size(); i++){
		shader->BindDirectionalLight(i, dirLights[i]);
	}
	shader->BindInt("numDirLights", static_cast<int>(dirLights.size()));

	//Point Lights
	for(unsigned int i = 0; i < pointLights.size(); i++){
		shader->BindPointLight(i, pointLights[i]);
	}
	shader->BindInt("numPointLights", static_cast<int>(pointLights.size()));

	//Spot Lights
	for(unsigned int i = 0; i < spotLights.size(); i++){
		shader->BindSpotLight(i, spotLights[i]);
	}
	shader->BindInt("numSpotLights", static_cast<int>(spotLights.size()));

	shader->BindTexture3D("noiseTexture", noiseTexture);
	shader->BindFloat("time", time);
	shader->BindFloat("speedMult", speedMult);
	shader->BindFloat("offsetMult", offsetMult);
	shader->BindInt("textureIsMoving", textureIsMoving);

	shader->BindTexture("material.diffuseMap", diffuseMap->TextureID());
	shader->BindTexture("material.specularMap", specularMap->TextureID());
	shader->BindFloat("material.shininess", shininess);
	shader->BindInt("material.receivesShadows", receivesShadows);
	shader->BindFloat("material.textureScale", textureScale);
}