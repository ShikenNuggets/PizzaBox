#include "SpotLight.h"

#include "../Shader.h"
#include "../RenderEngine.h"
#include "../../Math/Math.h"

using namespace PizzaBox;

SpotLight::SpotLight(float intensity_, const Color& lightColor_, float range_) : LightSource(intensity_, lightColor_), cutOff(12.5f), outerCutOff(0.91f), linear(0.09f), quadratic(0.032f){
	ambient = Color(0.0f, 0.0f, 0.0f);
	diffuse = Color(1.0f, 1.0f, 1.0f);
	specular = Color(1.0f, 1.0f, 1.0f);

	SetRange(range_);
}

SpotLight::~SpotLight(){
}

bool SpotLight::Initialize(GameObject* go_){
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);
	gameObject = go_;

	RenderEngine::RegisterSpotLight(this);
	return true;
}

void SpotLight::Destroy(){
	RenderEngine::UnregisterSpotLight(this);
	gameObject = nullptr;
}

void SpotLight::SetRange(float range_){
	range_ *= 10.0f;

	linear = (constant / Math::Sqrt(range_)) /range_;
	quadratic = ((constant - linear) / Math::Sqrt(range_)) /range_;
}

void SpotLight::HandleLight(Shader* shader, int id){
	shader->BindFloat("spotLights[" + std::to_string(id) + "].lightIntensity", intensity * 1000);
	shader->BindColor(("spotLights[" + std::to_string(id) + "].lightColor").c_str(), lightColor);

	shader->BindVector3(("spotLights[" + std::to_string(id) + "].position").c_str(), gameObject->GlobalPosition());
	shader->BindVector3(("spotLights[" + std::to_string(id) + "].direction").c_str(), gameObject->GetTransform()->GetForward());

	shader->BindFloat(("spotLights[" + std::to_string(id) + "].cutOff").c_str(), cutOff);
	shader->BindFloat(("spotLights[" + std::to_string(id) + "].outerCutOff").c_str(), outerCutOff);

	shader->BindColor(("spotLights[" + std::to_string(id) + "].ambient").c_str(), ambient);
	shader->BindColor(("spotLights[" + std::to_string(id) + "].diffuse").c_str(), diffuse);
	shader->BindColor(("spotLights[" + std::to_string(id) + "].specular").c_str(), specular);

	shader->BindFloat(("spotLights[" + std::to_string(id) + "].constant").c_str(), constant);
	shader->BindFloat(("spotLights[" + std::to_string(id) + "].linear").c_str(), linear);
	shader->BindFloat(("spotLights[" + std::to_string(id) + "].quadratic").c_str(), quadratic);
}