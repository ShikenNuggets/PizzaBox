#include "DefaultScene.h"
#include "../Engine/Graphics/MeshRender.h"
#include "../Engine/Audio/AudioListener.h"

using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){}

bool DefaultScene::Initialize(){
    gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::AudioListener());
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 0.0f));

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender());
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(Vault::Vector3(-8.0f, 8.0f, 0.0f));

	//Initialize all the gameobjects
	for(int i = 0; i < gameObjectList.size(); i++){
		gameObjectList[i]->Initialize();
	}

    return true;
}

void DefaultScene::Destroy(){}