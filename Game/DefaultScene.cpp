#include "DefaultScene.h"

using namespace GamePackage;

DefaultScene::DefaultScene(){}
DefaultScene::~DefaultScene(){}
bool DefaultScene::Initialize(){
	gameObjectList.push_back(new Vault::GameObject);
	return true;
}

void DefaultScene::Destroy(){}