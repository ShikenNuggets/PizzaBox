#include "ColorMaterial.h"

using namespace PizzaBox;

#include <glew.h>

#include "../../Resource/ResourceManager.h"
#include "../../Tools/Debug.h"
#include "../RenderEngine.h"

ColorMaterial::ColorMaterial(const Color& color_, float shiny_) : MeshMaterial("ColorShader"), color(color_), shininess(shiny_){
}

ColorMaterial::~ColorMaterial(){
}

bool ColorMaterial::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void ColorMaterial::Destroy(){
	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void ColorMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PntLight, const std::vector <SpotLight*>& StLight) const{
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindMatrix3("normalMatrix", Matrix3(model_));

	//Light
	shader->BindColor("BaseAmbient", RenderEngine::baseAmbient);						//Base Lighting on all Object so they appear 
		//Handles Point lighting
	int PntLightCounter = 0;
	for (PointLight* light : PntLight) {
		light->HandleLight(shader, PntLightCounter);
		PntLightCounter++;
	}
	shader->BindInt("NumPntLight",PntLightCounter);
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
	shader->BindColor("material.color", color);
	 
	shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());
}

void ColorMaterial::PossibleUpdate() {
}