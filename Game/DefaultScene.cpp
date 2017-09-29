#include "DefaultScene.h"
#include "../Engine/Graphics/MeshRender.h"

using namespace GamePackage;

DefaultScene::DefaultScene(){}
DefaultScene::~DefaultScene(){}
bool DefaultScene::Initialize(){
    gameObjectList.push_back(new Vault::GameObject);
	gameObjectList[0]->AddComponent(new Vault::MeshRender(/*material*/));
    return true;
}

void DefaultScene::Destroy(){}