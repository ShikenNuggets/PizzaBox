#include "DefaultScene.h"

#include "../Engine/Graphics/Camera.h"
#include "../Engine/Graphics/MeshRender.h"
#include "../Engine/Physic/Rigidbody.h"
#include "../Engine/Audio/AudioListener.h"
#include "../Engine/Audio/AudioSource.h"
#include "Scripts/CharacterController.h"

using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){}

bool DefaultScene::Initialize(){
	//Create all GameObjects for this scene
	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(0.0f, 0.0f, 30.0f);
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::Camera());
	//gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::AudioListener());
	gameObjectList[gameObjectList.size() - 1]->GetComponent<Vault::Camera>()->SetRenderMode(Vault::Camera::RenderMode::Perspective);

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(0.0f, 0.0f, 0.0f);
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetScale(2.0f, 2.0f, 2.0f);
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender("SkullModel"));
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new CharacterController());

	gameObjectList.push_back(new Vault::GameObject());									//This is the floor
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(0.0f, -10.0f, 0.0f);
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetScale(32.0f, 0.01f, 32.0f);
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender("CubeModel"));

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(0.0f, 20.0f, 0.0f);
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender("SkullModel"));
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::Rigidbody(10));
	gameObjectList[gameObjectList.size() - 1]->GetComponent<Vault::Rigidbody>()->Impulse(Vault::Vector3(-10.0f,0.0f,0.0f));

	/*gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(0.0f, 0.0f, 0.0f);
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender("SkullModel"));*/
	

	
	
	for(int i = 0; i < 200; i++){
		gameObjectList.push_back(new Vault::GameObject());
		gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(20.0f, i * 0.5f, -i * 5.0f);
		gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender("SkullModel"));
		gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::Rigidbody(10));
	}

	//Initialize all GameObjects
	for(Vault::GameObject* go : gameObjectList){
		go->Initialize();
	}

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