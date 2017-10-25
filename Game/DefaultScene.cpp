#include "DefaultScene.h"
#include "../Engine/Graphics/MeshRender.h"
#include "../Engine/Physic/Rigidbody.h"
#include "../Engine/Audio/AudioListener.h"

using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){}

bool DefaultScene::Initialize(){
	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[0]->AddComponent(new Vault::Camera());
	gameObjectList[0]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 20.0f));
	gameObjectList[0]->GetComponent<Vault::Camera>()->SetRenderMode(Vault::Camera::RenderMode::Orthographic);

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[1]->AddComponent(new Vault::MeshRender("Resources/Models/chair.obj"));
	gameObjectList[1]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 0.0f));
		//child Object
		gameObjectList[1]->AddChild(new Vault::GameObject());
		gameObjectList[1]->GetChild(0)->AddComponent(new Vault::MeshRender("Resources/Models/skull.obj"));
		gameObjectList[1]->GetChild(0)->GetTransform()->SetPosition(Vault::Vector3(-5.0f, 2.0f, 0.0f));
		
	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[2]->AddComponent(new Vault::MeshRender("Resources/Models/sphere.obj"));
	gameObjectList[2]->AddComponent(new Vault::Rigidbody(10));
	gameObjectList[2]->GetTransform()->SetPosition(Vault::Vector3(-5.0f, 2.0f, 0.0f));

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[3]->AddComponent(new Vault::MeshRender("Resources/Models/skull.obj"));
	//gameObjectList[3]->AddComponent(new Vault::Rigidbody(10));
	gameObjectList[3]->GetTransform()->SetPosition(Vault::Vector3(-8.0f, 8.0f, 0.0f));

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[4]->AddComponent(new Vault::MeshRender("Resources/Models/chair.obj"));
	gameObjectList[4]->GetTransform()->SetPosition(Vault::Vector3(3.0f, 0.0f, 0.0f));
	gameObjectList[4]->GetTransform()->SetRotation(270.0f, Vault::Vector3(0.0f, 0.0f, 1.0f));
	
	return true;
}

void DefaultScene::Destroy(){}