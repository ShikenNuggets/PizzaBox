#include "MeshRender.h"

#include "Graphics/RenderEngine.h"
#include "Math/Matrix.h"
#include "Tools/Debug.h"
#include "Resource/ResourceManager.h"
#include "Graphics/Color.h"
#include "Graphics/Materials/TexturedMaterial.h"
#include "Graphics/Models/ModelLoader.h"
#include "Core/GameManager.h"

using namespace PizzaBox;

MeshRender::MeshRender(const std::string& modelName_) : Component(), modelName(modelName_), model(nullptr), material(nullptr){
	_ASSERT(!modelName_.empty());
}

MeshRender::MeshRender(const std::string modelName_, MeshMaterial* material_) : Component(), modelName(modelName_), model(nullptr), material(material_){
	_ASSERT(!modelName_.empty());
}

MeshRender::MeshRender(const std::string modelName_, const std::string textureName_) : Component(), modelName(modelName_), model(nullptr){
	_ASSERT(!textureName_.empty());
	material = new TexturedMaterial(textureName_);
}

MeshRender::~MeshRender(){
}

bool MeshRender::Initialize(GameObject* go_){
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	model = ResourceManager::LoadResource<Model>(modelName);
	if(model == nullptr){
		Debug::LogError("Model was not loaded correctly", __FILE__, __LINE__);
		return false;
	}

	if(material == nullptr){
		auto mats = ModelLoader::LoadMaterials(model->GetFileName());
		if(mats.size() < 0){
			Debug::LogError("Materials could not be loaded from model file!", __FILE__, __LINE__);
			return false;
		}

		material = mats[0];
	}

	if(material->Initialize() == false){
		Debug::LogError("Material could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	RenderEngine::RegisterMeshRender(this);
	return true;
}

void MeshRender::Destroy(){
	RenderEngine::UnregisterMeshRender(this);

	if(model != nullptr){
		ResourceManager::UnloadResource(modelName);
		model = nullptr;
	}

	if(material != nullptr){
		material->Destroy();
		delete material;
		material = nullptr;
	}

	gameObject = nullptr;
}

void MeshRender::Render(Camera* camera_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight){
	//Make sure we're getting a valid Camera pointer
	_ASSERT(camera_ != nullptr);
	//Make sure we have a model to render
	_ASSERT(model != nullptr);
	//Make sure we have a material
	_ASSERT(material != nullptr);

	Matrix4 modelMatrix = gameObject->GetTransform()->GetTransformation();

	material->Update();
	material->Render(camera_, modelMatrix, DirLight, PointLight, SpotLight);
	for(Mesh* mesh : model->meshList){
		mesh->Render();
	}
}

void MeshRender::SetMaterial(MeshMaterial* material_){
	//Must be a valid MeshMaterial pointer
	_ASSERT(material_ != nullptr);

	if(material != nullptr){
		material->Destroy();
		delete material;
		material = nullptr;
	}

	material = material_;
	if(material->Initialize() == false){
		Debug::DisplayFatalErrorMessage("Material Initialization Error", "New material could not be initialized!");
		GameManager::Stop();
	}
}