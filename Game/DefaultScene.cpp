#include "DefaultScene.h"
#include "../Engine/Graphics/MeshRender.h"
#include "../Engine/Physic/Rigidbody.h"

using namespace GamePackage;

DefaultScene::DefaultScene(){}
DefaultScene::~DefaultScene(){}
bool DefaultScene::Initialize(){
	gameObjectList.push_back(new Vault::GameObject);
	gameObjectList[0]->AddComponent(new Vault::MeshRender(/*material*/));
	gameObjectList[0]->AddComponent(new Vault::Rigidbody(10));
	gameObjectList[0]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 0.0f));

	gameObjectList.push_back(new Vault::GameObject);
	gameObjectList[1]->AddComponent(new Vault::MeshRender(/*material*/));
	gameObjectList[1]->AddComponent(new Vault::Rigidbody(10));
	gameObjectList[1]->GetTransform()->SetPosition(Vault::Vector3(-5.0f, 2.0f, 0.0f));

	gameObjectList.push_back(new Vault::GameObject);
	gameObjectList[2]->AddComponent(new Vault::MeshRender(/*material*/));
	gameObjectList[2]->AddComponent(new Vault::Rigidbody(10));
	gameObjectList[2]->GetTransform()->SetPosition(Vault::Vector3(-8.0f, 8.0f, 0.0f));

	return true;
}

void DefaultScene::Destroy(){}