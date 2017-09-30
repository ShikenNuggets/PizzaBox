#include "DefaultScene.h"
#include "../Engine/Graphics/MeshRender.h"

using namespace GamePackage;

DefaultScene::DefaultScene(){}

DefaultScene::~DefaultScene(){}

bool DefaultScene::Initialize(){
    gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender(/*material*/));
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 0.0f));
	gameObjectList[gameObjectList.size() - 1]->Initialize();

    return true;
}

void DefaultScene::Destroy(){}