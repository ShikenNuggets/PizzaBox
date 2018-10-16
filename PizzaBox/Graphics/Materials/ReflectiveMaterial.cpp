#include "ReflectiveMaterial.h"
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"

using namespace PizzaBox;
const float ReflectiveMaterial::air = 1.00f;
const float ReflectiveMaterial::water = 1.33f;
const float ReflectiveMaterial::ice = 1.309f;
const float ReflectiveMaterial::glass = 1.52f;
const float ReflectiveMaterial::diamond = 2.42f;

ReflectiveMaterial::ReflectiveMaterial(GLuint SkyBoxTexture_,bool isReflective_,float refractionIndex_) : MeshMaterial("ReflectiveShader"), SkyboxTexture(SkyBoxTexture_), isReflective(isReflective_), refractionIndex(refractionIndex_)
{
}


ReflectiveMaterial::~ReflectiveMaterial()
{
}

bool ReflectiveMaterial::Initialize() {

	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if (shader == nullptr) {
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}
	return true;
}


	void ReflectiveMaterial::Render(const Camera* camera_, const Matrix4& model_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PntLight, const std::vector <SpotLight*>& StLight) const {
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
		shader->BindInt("NumPntLight", PntLightCounter);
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
		shader->BindInt("isReflective", isReflective);
		shader->BindTexture(GL_TEXTURE_CUBE_MAP, SkyboxTexture);
		shader->BindFloat("refractionIndex", refractionIndex);
		shader->BindVector3("viewPos", camera_->GetGameObject()->GlobalPosition());
		
	}


	void ReflectiveMaterial::Destroy() {


		if (shader != nullptr) {
			ResourceManager::UnloadResource(shaderName);
			shader = nullptr;
		}


	}

