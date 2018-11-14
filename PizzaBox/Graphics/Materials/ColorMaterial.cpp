#include "ColorMaterial.h"

using namespace PizzaBox;

#include <glew.h>

#include "../../Resource/ResourceManager.h"
#include "../../Tools/Debug.h"
#include "../RenderEngine.h"

ColorMaterial::ColorMaterial(const Color& color_, float shiny_) : MeshMaterial("ColorShader"), color(color_), shininess(shiny_){
	projectionMatrixID = 0;
	viewMatrixID = 0;
	modelMatrixID = 0;
	normalMatrixID = 0;
	viewPosID = 0;
	baseAmbientID = 0;
	dirLightCountID = 0;
	pointLightCountID = 0;
	spotLightCountID = 0;
	materialShininessID = 0;
	materialColorID = 0;
}

ColorMaterial::~ColorMaterial(){
}

bool ColorMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	projectionMatrixID = shader->GetUniformID("projectionMatrix");
	viewMatrixID = shader->GetUniformID("viewMatrix");
	modelMatrixID = shader->GetUniformID("modelMatrix");
	normalMatrixID = shader->GetUniformID("normalMatrix");
	viewPosID = shader->GetUniformID("viewPos");
	baseAmbientID = shader->GetUniformID("BaseAmbient");
	dirLightCountID = shader->GetUniformID("NumDirLight");
	pointLightCountID = shader->GetUniformID("NumPntLight");
	spotLightCountID = shader->GetUniformID("NumSPLight");
	materialShininessID = shader->GetUniformID("material.shininess");
	materialColorID = shader->GetUniformID("material.color");
	
	return true;
}

void ColorMaterial::Destroy(){
	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void ColorMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector <SpotLight*>& spotLights_) const{
	shader->Use();

	shader->BindMatrix4(projectionMatrixID, camera_->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID, camera_->GetViewMatrix());
	shader->BindMatrix4(modelMatrixID, model_);
	shader->BindMatrix3(normalMatrixID, model_.ToMatrix3());
	shader->BindVector3(viewPosID, camera_->GetGameObject()->GlobalPosition());

	shader->BindColor(baseAmbientID, RenderEngine::baseAmbient);

	//Directional Lights
	shader->BindInt(dirLightCountID, static_cast<GLint>(dirLights_.size()));
	for(unsigned int i = 0; i < dirLights_.size(); i++){
		shader->BindDirectionalLight(i, dirLights_[i]);
	}

	//Point Lights
	shader->BindInt(pointLightCountID, static_cast<GLint>(pointLights_.size()));
	for(unsigned int i = 0; i < pointLights_.size(); i++){
		shader->BindPointLight(i, pointLights_[i]);
	}

	//Spotlights
	shader->BindInt(spotLightCountID, static_cast<GLint>(spotLights_.size()));
	for(unsigned int i = 0; i < spotLights_.size(); i++){
		shader->BindSpotLight(i, spotLights_[i]);
	}

	//Material
	shader->BindFloat(materialShininessID, shininess);
	shader->BindColor(materialColorID, color);
}

void ColorMaterial::Update(){
}