#include "DefaultScene.h"

#include "../Engine/Graphics/Camera.h"
#include "../Engine/Graphics/MeshRender.h"
#include "../Engine/Physic/Rigidbody.h"
#include "../Engine/Audio/AudioListener.h"
#include "../Engine/Resource/ResourceManager.h"
#include "../Engine/Graphics/Model.h"
using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){}

bool DefaultScene::Initialize(){
	//Init Resource
	Vault::ResourceManager::AddResource("skull", new Vault::Model("Resources/Models/skull.obj"));
	//Init Game Objects
	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[0]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 20.0f));
	gameObjectList[0]->GetComponent<Vault::Camera>()->SetRenderMode(Vault::Camera::RenderMode::Perspective);

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[1]->AddComponent(new Vault::MeshRender("skull"));
	gameObjectList[1]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 0.0f));

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[2]->AddComponent(new Vault::MeshRender("skull"));
	gameObjectList[2]->AddComponent(new Vault::Rigidbody(10));
	gameObjectList[2]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 10.0f, 0.0f));
	
	return true;
}

void DefaultScene::Destroy(){
	for(Vault::GameObject* go : gameObjectList){
		go->Destroy();
		delete go;
		go = nullptr;
	}

	gameObjectList.clear();
	gameObjectList.shrink_to_fit();
}