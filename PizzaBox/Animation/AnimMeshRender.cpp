#include "AnimMeshRender.h"

#include "Core/GameManager.h"
#include "Graphics/RenderEngine.h"
#include "Graphics/Materials/ColorMaterial.h"
#include "Graphics/Materials/TexturedMaterial.h"
#include "Resource/ResourceManager.h"
#include "Tools/Debug.h"
#include "../Graphics/Effects/Shadows.h"
using namespace PizzaBox;

AnimMeshRender::AnimMeshRender(const std::string& modelName_, const std::string& textureName_, Animator* animator_) : Component(), modelName(modelName_), model(nullptr), material(nullptr), animator(animator_), jointUniforms(){
	_ASSERT(!modelName.empty());
	_ASSERT(!textureName_.empty());

	if(animator != nullptr){
		material = new TexturedMaterial(textureName_, true);
	}else{
		material = new TexturedMaterial(textureName_);
	}
}

AnimMeshRender::AnimMeshRender(const std::string& modelName_, const Color& color_, Animator* animator_) : Component(), modelName(modelName_), model(nullptr), material(nullptr), animator(animator_), jointUniforms(){
	_ASSERT(!modelName_.empty());

	if(animator != nullptr){
		material = new ColorMaterial(color_, true);
	}else{
		material = new ColorMaterial(color_);
	}
}

AnimMeshRender::~AnimMeshRender(){
	#ifdef _DEBUG
	if(model != nullptr || material != nullptr || animator != nullptr || !jointUniforms.empty()){
		Debug::LogWarning("Memory leak detected in AnimMeshRender!", __FILE__, __LINE__);
		Destroy();
	}
	#endif //_DEBUG
}

bool AnimMeshRender::Initialize(GameObject* go_){
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	model = ResourceManager::LoadResource<AnimModel>(modelName);
	if(model == nullptr || model->meshList.size() == 0){
		Debug::LogError("Model was not loaded correctly", __FILE__, __LINE__);
		return false;
	}

	if(material->Initialize() == false){
		Debug::LogError("Material could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	if(animator != nullptr && animator->Initialize(model) == false){
		Debug::LogError("Animator could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	SetupJointUniforms();

	RenderEngine::RegisterAnimMeshRender(this);

	return true;
}

void AnimMeshRender::Destroy(){
	RenderEngine::UnregisterAnimMeshRender(this);
	
	jointUniforms.clear();
	jointUniforms.shrink_to_fit();

	if(animator != nullptr){
		animator->Destroy();
		delete animator;
		animator = nullptr;
	}

	if(material != nullptr){
		material->Destroy();
		delete material;
		material = nullptr;
	}

	if(model != nullptr){
		ResourceManager::UnloadResource(modelName);
		model = nullptr;
	}

	gameObject = nullptr;
}

void AnimMeshRender::Update(float deltaTime_){
	if(animator != nullptr){
		animator->Update(deltaTime_);
	}
}

void AnimMeshRender::Render(Camera* camera_, const std::vector<DirectionalLight*>& dirLights, const std::vector<PointLight*>& pointLights, const std::vector<SpotLight*>& spotLights, ShadowInfo* depthMap_) const{
	//Make sure we're getting a valid Camera pointer
	_ASSERT(camera_ != nullptr);
	//Make sure we have a model to render
	_ASSERT(model != nullptr);
	//Make sure we have a material
	_ASSERT(material != nullptr);

	Matrix4 modelMatrix = gameObject->GetTransform()->GetTransformation();

	material->Update();
	material->Render(camera_, modelMatrix, dirLights, pointLights, spotLights, depthMap_);

	if(animator != nullptr){
		for(unsigned int i = 0; i < model->skeleton->GetJointCount(); i++){
			material->GetShader()->BindMatrix4(jointUniforms[i], animator->GetJointTransform(i));
		}
	}

	for(AnimMesh* mesh : model->meshList){
		mesh->Render();
	}
}

void AnimMeshRender::SetMaterial(MeshMaterial* material_){
	//Must be a valid AnimMaterial pointer
	_ASSERT(material_ != nullptr);

	if(material != nullptr){
		jointUniforms.clear();
		
		material->Destroy();
		delete material;
		material = nullptr;
	}

	material = material_;
	if(material->Initialize() == false){
		Debug::DisplayFatalErrorMessage("Material Initialization Error", "New material could not be initialized!");
		GameManager::Stop();
	}

	SetupJointUniforms();
}

void AnimMeshRender::SetAnimator(Animator* animator_){
	if(animator != nullptr){
		animator->Destroy();
		delete animator;
		animator = nullptr;
	}

	if(animator_ == nullptr){
		return;
	}

	animator = animator_;
	if(animator->Initialize(model) == false){
		Debug::DisplayFatalErrorMessage("Material Initialization Error", "New material could not be initialized!");
		GameManager::Stop();
	}

	SetupJointUniforms();
}

void AnimMeshRender::SetupJointUniforms(){
	if(animator == nullptr){
		return;
	}

	jointUniforms.clear();
	jointUniforms.reserve(model->skeleton->GetJointCount());

	for(unsigned int i = 0; i < model->skeleton->GetJointCount(); i++){
		jointUniforms.push_back(Uniform(material->GetShader(), "bones[" + std::to_string(i) + "]"));
	}

	jointUniforms.shrink_to_fit();
}