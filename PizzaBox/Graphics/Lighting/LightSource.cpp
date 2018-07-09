#include "LightSource.h"
 #include "../Shader.h"
 #include "../../Object/GameObject.h"
 using namespace PizzaBox;

LightSource::LightSource(const LightType lightType_) :Component(), lightType(lightType_), ambient(Color(0.3f, 0.3f, 0.3f)), diffuse(Color(0.8f, 0.8f, 0.8f)), specular(Color(1.0f, 1.0f, 1.0f)) {
	
		
 }

LightSource::~LightSource() {
	
		
		
}
bool LightSource::Initialize(GameObject* go_) {
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr); 
	gameObject = go_;

	//Initializes default variables 
	constant = 1.0f;
	linear = 0.09f;
	quadratic = 0.032f;
	
	return true;
}

void LightSource::Destroy() {
	gameObject = nullptr;
}

void LightSource::SetParameters(Color ambient_, Color diffuse_, Color specular_) {
	ambient = ambient_;
	diffuse = diffuse_;
	specular = specular_;
	
}

void LightSource::SetPointFloats(float constant_, float linear_, float quadratic_) {
	constant = constant_;
	linear = linear_;
	quadratic = quadratic_;
	
}

void LightSource::HandleLight(Shader* shader, int id) {
	shader->Use();

	shader->BindVector3("lightPos", gameObject->GlobalPosition());
	if (lightType == LightType::Directional) {
		shader->BindVector3(("directionalLights[" + std::to_string(id) + "].direction").c_str(), Vector3(-0.2f, -1.0f, -0.3f));
		shader->BindColor(("directionalLights[" + std::to_string(id) + "].ambient").c_str(), ambient);
		shader->BindColor(("directionalLights[" + std::to_string(id) + "].diffuse").c_str(), diffuse);
		shader->BindColor(("directionalLights[" + std::to_string(id) + "].specular").c_str(), specular);
	}
	else if (lightType == LightType::Point) {
		shader->BindVector3(("pointLights[" + std::to_string(id) + "].position").c_str(), gameObject->GlobalPosition());
		shader->BindColor( ("pointLights[" + std::to_string(id) + "].ambient").c_str(), ambient);
		shader->BindColor( ("pointLights[" + std::to_string(id) + "].diffuse").c_str(), diffuse);
		shader->BindColor( ("pointLights[" + std::to_string(id) + "].specular").c_str(), specular);
		shader->BindFloat(   ("pointLights[" + std::to_string(id) + "].constant").c_str(), constant);
		shader->BindFloat(   ("pointLights[" + std::to_string(id) + "].linear").c_str(), linear);
		shader->BindFloat(   ("pointLights[" + std::to_string(id) + "].quadratic").c_str(), quadratic);
	}
}