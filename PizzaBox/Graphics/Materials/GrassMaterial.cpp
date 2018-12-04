#include "GrassMaterial.h"
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Core/Time.h"
#include "../../Tools/Random.h"
using namespace PizzaBox;

GrassMaterial::GrassMaterial(const std::string diffMap_, const std::string specMap_, const std::string normalMap_, const float shiny_,const float x_sway_,const float y_sway_,const float z_sway_,const float frequency_) : MeshMaterial("GrassShader"), diffuseMapName(diffMap_), diffuseMap(nullptr), specularMap(nullptr), normalMapName(normalMap_), normalMap(nullptr), shininess(shiny_), x_sway(x_sway_),y_sway(y_sway_),z_sway(z_sway_),frequency(frequency_) ,time(0.0f) {
		_ASSERT(!diffuseMapName.empty());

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
		x_swayID = 0;
		y_swayID = 0;
		z_swayID = 0;
		frequencyID = 0;
	}

bool GrassMaterial::Initialize() {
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

	SetupUniforms();

	return true;
}

GrassMaterial::~GrassMaterial()
{
}

void GrassMaterial::Destroy() {
	CleanupUniforms();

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

void GrassMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector<DirectionalLight*>& dirLights_, const std::vector<PointLight*>& pointLights_, const std::vector<SpotLight*>& spotLights_) const {
	shader->Use();

	shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
	shader->BindMatrix4(modelMatrixID->id, model_);
	shader->BindMatrix3(normalMatrixID->id, model_.ToMatrix3());
	shader->BindVector3(viewPosID->id, camera_->GetGameObject()->GlobalPosition());

	shader->BindColor(baseAmbientID->id, RenderEngine::baseAmbient);

	shader->BindInt(dirLightCountID->id, static_cast<GLint>(dirLights_.size()));
	for (unsigned int i = 0; i < dirLights_.size(); i++) {
		shader->BindDirectionalLight(i, dirLights_[i]);
	}

	shader->BindInt(pointLightCountID->id, static_cast<GLint>(pointLights_.size()));
	for (unsigned int i = 0; i < pointLights_.size(); i++) {
		shader->BindPointLight(i, pointLights_[i]);
	}

	shader->BindInt(spotLightCountID->id, static_cast<GLint>(spotLights_.size()));
	for (unsigned int i = 0; i < spotLights_.size(); i++) {
		shader->BindSpotLight(i, spotLights_[i]);
	}
	//Time
	shader->BindFloat(timeID->id, time);
	//sway and frequency of grass
	shader->BindFloat(x_swayID->id, x_sway);
	shader->BindFloat(y_swayID->id, y_sway);
	shader->BindFloat(z_swayID->id, z_sway);
	shader->BindFloat(frequencyID->id, frequency);
	//Material
	shader->BindFloat(materialShininessID->id, shininess);
	//Texture
	shader->BindTexture(GL_TEXTURE0, diffuseMap->TextureID());
	shader->BindTexture(GL_TEXTURE1, specularMap->TextureID());
}

void GrassMaterial::SetupUniforms() {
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
	x_swayID = new Uniform(shader, "x_sway");
	y_swayID = new Uniform(shader, "y_sway");
	z_swayID = new Uniform(shader, "z_sway");
	frequencyID = new Uniform(shader, "frequency");
	
}

void GrassMaterial::Update() {

	time += Time::DeltaTime();

}
void GrassMaterial::CleanupUniforms() {
	if (projectionMatrixID != nullptr) {
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	}

	if (viewMatrixID != nullptr) {
		delete viewMatrixID;
		viewMatrixID = nullptr;
	}

	if (modelMatrixID != nullptr) {
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}

	if (normalMatrixID != nullptr) {
		delete normalMatrixID;
		normalMatrixID = nullptr;
	}

	if (viewPosID != nullptr) {
		delete viewPosID;
		viewPosID = nullptr;
	}

	if (baseAmbientID != nullptr) {
		delete baseAmbientID;
		baseAmbientID = nullptr;
	}

	if (pointLightCountID != nullptr) {
		delete pointLightCountID;
		pointLightCountID = nullptr;
	}

	if (dirLightCountID != nullptr) {
		delete dirLightCountID;
		dirLightCountID = nullptr;
	}

	if (spotLightCountID != nullptr) {
		delete spotLightCountID;
		spotLightCountID = nullptr;
	}

	if (materialShininessID != nullptr) {
		delete materialShininessID;
		materialShininessID = nullptr;
	}
	if (timeID != nullptr) {
		delete timeID;
		timeID = nullptr;
	}
	if (x_swayID != nullptr) {
		delete x_swayID;
		x_swayID = nullptr;
	}
	if (y_swayID != nullptr) {
		delete y_swayID;
		y_swayID = nullptr;
	}
	if (z_swayID != nullptr) {
		delete z_swayID;
		z_swayID = nullptr;
	}

	if (frequencyID != nullptr) {
		delete frequencyID;
		frequencyID = nullptr;
	}

}