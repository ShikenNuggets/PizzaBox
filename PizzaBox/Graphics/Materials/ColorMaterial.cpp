#include "ColorMaterial.h"

#include <glew.h>

#include "Resource/ResourceManager.h"
#include "Graphics/RenderEngine.h"
#include "Tools/Debug.h"

using namespace PizzaBox;

ColorMaterial::ColorMaterial(const Color& color_, bool animated_, float shiny_) : MeshMaterial("ColorShader"), color(color_), shininess(shiny_){
	if(animated_){
		shaderName = "AnimColorShader";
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
	materialColorID = nullptr;
	fogColorID = nullptr;
	fogDensityID = nullptr;
	fogGradientID = nullptr;
}

ColorMaterial::~ColorMaterial(){
	#ifdef _DEBUG
	if(projectionMatrixID != nullptr || viewMatrixID != nullptr || modelMatrixID != nullptr ||
		normalMatrixID != nullptr || viewPosID != nullptr || baseAmbientID != nullptr ||
		dirLightCountID != nullptr || pointLightCountID != nullptr || spotLightCountID != nullptr ||
		materialShininessID != nullptr || materialColorID != nullptr || fogColorID != nullptr || fogDensityID != nullptr || fogGradientID != nullptr){

		Debug::LogError("Memory Leak Detected in ColorMaterial!", __FILE__, __LINE__);
		Destroy();
	}
	#endif //_DEBUG
}

bool ColorMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	SetupUniforms();
	
	return true;
}

void ColorMaterial::Destroy(){
	CleanupUniforms();

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void ColorMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector <SpotLight*>& spotLights_) const{
	shader->Use();

	shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
	shader->BindMatrix4(modelMatrixID->id, model_);
	shader->BindMatrix3(normalMatrixID->id, model_.ToMatrix3());
	shader->BindVector3(viewPosID->id, camera_->GetGameObject()->GlobalPosition());
	shader->BindColor(fogColorID->id, RenderEngine::GetFogColor());
	shader->BindFloat(fogDensityID->id, RenderEngine::GetFogDensity());
	shader->BindFloat(fogGradientID->id, RenderEngine::GetFogGradient());
	shader->BindColor(baseAmbientID->id, RenderEngine::baseAmbient);

	//Directional Lights
	shader->BindInt(dirLightCountID->id, static_cast<GLint>(dirLights_.size()));
	for(unsigned int i = 0; i < dirLights_.size(); i++){
		shader->BindDirectionalLight(i, dirLights_[i]);
	}

	//Point Lights
	shader->BindInt(pointLightCountID->id, static_cast<GLint>(pointLights_.size()));
	for(unsigned int i = 0; i < pointLights_.size(); i++){
		shader->BindPointLight(i, pointLights_[i]);
	}

	//Spotlights
	shader->BindInt(spotLightCountID->id, static_cast<GLint>(spotLights_.size()));
	for(unsigned int i = 0; i < spotLights_.size(); i++){
		shader->BindSpotLight(i, spotLights_[i]);
	}

	//Material
	shader->BindFloat(materialShininessID->id, shininess);
	shader->BindColor(materialColorID->id, color);
}

void ColorMaterial::SetupUniforms(){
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
	materialColorID = new Uniform(shader, "material.color");
	fogColorID = new Uniform(shader, "fogColor");
	fogDensityID = new Uniform(shader, "density");
	fogGradientID = new Uniform(shader, "gradient");
}

void ColorMaterial::CleanupUniforms(){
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

	if(materialColorID != nullptr){
		delete materialColorID;
		materialColorID = nullptr;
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