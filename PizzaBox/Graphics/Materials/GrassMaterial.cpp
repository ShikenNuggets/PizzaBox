#include "GrassMaterial.h"

#include "Graphics/RenderEngine.h"
#include "Core/Time.h"
#include "Resource/ResourceManager.h"
#include "Tools/Random.h"

using namespace PizzaBox;

GrassMaterial::GrassMaterial(const std::string& diffMap_, const std::string& specMap_, const std::string& normalMap_, float shiny_, float xSway_, float ySway_, float zSway_, float frequency_) : MeshMaterial("GrassShader"), diffuseMapName(diffMap_), diffuseMap(nullptr), specularMap(nullptr), normalMapName(normalMap_), normalMap(nullptr), shininess(shiny_), xSway(xSway_), ySway(ySway_), zSway(zSway_), frequency(frequency_), time(0.0f){
	_ASSERT(!diffuseMapName.empty());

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

	projectionMatrixID = nullptr;
	viewMatrixID = nullptr;
	modelMatrixID = nullptr;
	normalMatrixID = nullptr;
	viewPosID = nullptr;
	baseAmbientID = nullptr;
	dirLightCountID = nullptr;
	pointLightCountID = nullptr;
	spotLightCountID = nullptr;
	materialShininessID = nullptr;
	xSwayID = nullptr;
	ySwayID = nullptr;
	zSwayID = nullptr;
	frequencyID = nullptr;
	timeID = nullptr;
	fogColorID = nullptr;
	fogDensityID = nullptr;
	fogGradientID = nullptr;
}

GrassMaterial::~GrassMaterial(){
}

bool GrassMaterial::Initialize(){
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

	SetupUniforms();

	return true;
}

void GrassMaterial::Destroy(){
	CleanupUniforms();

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

void GrassMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights_) const{
	shader->Use();

	shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
	shader->BindMatrix4(modelMatrixID->id, model_);
	shader->BindMatrix3(normalMatrixID->id, model_.ToMatrix3());
	shader->BindVector3(viewPosID->id, camera_->GetGameObject()->GlobalPosition()); 
	shader->BindColor(baseAmbientID->id, RenderEngine::baseAmbient);

	shader->BindInt(dirLightCountID->id, static_cast<GLint>(dirLights_.size()));
	for(unsigned int i = 0; i < dirLights_.size(); i++){
		shader->BindDirectionalLight(i, dirLights_[i]);
	}

	shader->BindInt(pointLightCountID->id, static_cast<GLint>(pointLights_.size()));
	for(unsigned int i = 0; i < pointLights_.size(); i++){
		shader->BindPointLight(i, pointLights_[i]);
	}

	shader->BindInt(spotLightCountID->id, static_cast<GLint>(spotLights_.size()));
	for(unsigned int i = 0; i < spotLights_.size(); i++){
		shader->BindSpotLight(i, spotLights_[i]);
	}

	//Time
	shader->BindFloat(timeID->id, time);

	//Sway and frequency of grass
	shader->BindFloat(xSwayID->id, xSway);
	shader->BindFloat(ySwayID->id, ySway);
	shader->BindFloat(zSwayID->id, zSway);
	shader->BindFloat(frequencyID->id, frequency);
	shader->BindColor(fogColorID->id, RenderEngine::GetFogColor());
	//Material
	shader->BindFloat(materialShininessID->id, shininess);

	//Texture
	shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
	shader->BindTexture(GL_TEXTURE1, specularMap->TextureID());
	shader->BindFloat(fogDensityID->id, RenderEngine::GetFogDensity());
	shader->BindFloat(fogGradientID->id, RenderEngine::GetFogGradient());
}

void GrassMaterial::SetupUniforms(){
	projectionMatrixID = new Uniform(shader, "projectionMatrix");
	viewMatrixID = new Uniform(shader, "viewMatrix");
	modelMatrixID = new Uniform(shader, "modelMatrix");
	normalMatrixID = new Uniform(shader, "normalMatrix");
	viewPosID = new Uniform(shader, "viewPos");
	baseAmbientID = new Uniform(shader, "BaseAmbient");
	dirLightCountID = new Uniform(shader, "NumDirLight");
	pointLightCountID = new Uniform(shader, "NumPntLight");
	spotLightCountID = new Uniform(shader, "NumSPLight");
	materialShininessID = new Uniform(shader, "material.shininess");
	timeID = new Uniform(shader, "time");
	xSwayID = new Uniform(shader, "x_sway");
	ySwayID = new Uniform(shader, "y_sway");
	zSwayID = new Uniform(shader, "z_sway");
	frequencyID = new Uniform(shader, "frequency");	
	fogColorID = new Uniform(shader, "fogColor");
	fogDensityID = new Uniform(shader, "density");
	fogGradientID = new Uniform(shader, "gradient");
}

void GrassMaterial::Update(){
	time += Time::DeltaTime();
}

void GrassMaterial::CleanupUniforms(){
	if(projectionMatrixID != nullptr){
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	}

	if(viewMatrixID != nullptr){
		delete viewMatrixID;
		viewMatrixID = nullptr;
	}

	if(modelMatrixID != nullptr){
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}

	if(normalMatrixID != nullptr){
		delete normalMatrixID;
		normalMatrixID = nullptr;
	}

	if(viewPosID != nullptr){
		delete viewPosID;
		viewPosID = nullptr;
	}

	if(baseAmbientID != nullptr){
		delete baseAmbientID;
		baseAmbientID = nullptr;
	}

	if(pointLightCountID != nullptr){
		delete pointLightCountID;
		pointLightCountID = nullptr;
	}

	if(dirLightCountID != nullptr){
		delete dirLightCountID;
		dirLightCountID = nullptr;
	}

	if(spotLightCountID != nullptr){
		delete spotLightCountID;
		spotLightCountID = nullptr;
	}

	if(materialShininessID != nullptr){
		delete materialShininessID;
		materialShininessID = nullptr;
	}

	if(timeID != nullptr){
		delete timeID;
		timeID = nullptr;
	}

	if(xSwayID != nullptr){
		delete xSwayID;
		xSwayID = nullptr;
	}

	if(ySwayID != nullptr){
		delete ySwayID;
		ySwayID = nullptr;
	}

	if(zSwayID != nullptr){
		delete zSwayID;
		zSwayID = nullptr;
	}

	if(frequencyID != nullptr){
		delete frequencyID;
		frequencyID = nullptr;
	}

	if(fogColorID != nullptr){
		delete fogColorID;
		fogColorID = nullptr;
	}

	if(fogDensityID != nullptr){
		delete fogDensityID;
		fogDensityID = nullptr;
	}

	if(fogGradientID != nullptr){
		delete fogGradientID;
		fogGradientID = nullptr;
	}
}