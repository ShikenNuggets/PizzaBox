#include "ColorMaterial.h"

using namespace PizzaBox;

#include <glew.h>

#include "../../Resource/ResourceManager.h"
#include "../../Tools/Debug.h"

ColorMaterial::ColorMaterial(const Color& color_, bool lit_, float shiny_) : MeshMaterial("ColorShader", lit_), color(color_), shininess(shiny_){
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

void ColorMaterial::Render(const Camera* camera_, const Matrix4& model_) const{
	shader->Use();

	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", camera_->GetViewMatrix());
	shader->BindMatrix4("modelMatrix", model_);
	shader->BindMatrix3("normalMatrix", Matrix3(model_));

	//Light
	shader->BindVector3("light.position", Vector3(0.0f, 15.0f, 20.0f));
	shader->BindColor("light.ambient", Color(0.3f, 0.3f, 0.3f));
	shader->BindColor("light.diffuse", Color(0.8f, 0.8f, 0.8f));
	shader->BindColor("light.specular", Color(1.0f, 1.0f, 1.0f));

	//Material
	shader->BindFloat("material.shininess", shininess);
	shader->BindColor("material.color", color);

	shader->BindInt("isLit", lit);
	shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());
}