#include "LogoScene.h"

// Engine includes
//#include <Graphics/Sky/SkyBox.h>
#include <Graphics/UI/UIManager.h>
#include <Graphics/UI/ImageUI.h>
// Componets includes
#include <Graphics/Camera.h>
//#include <Graphics/MeshRender.h> 
//#include <Audio/AudioListener.h>
//#include <Audio/AudioSource.h> 
// Script includes
#include "../Scripts/LogoManager.h" 

using namespace GamePackage;

LogoScene::LogoScene() : Scene()
{
}
 
LogoScene::~LogoScene()
{
}

bool LogoScene::Initialize() {
	// Skybox
	//SetSky(new PizzaBox::SkyBox("LakeSkybox", "SkyBoxShader", 1000.0f));

	// Create all GameObjects for this scene
	PizzaBox::GameObject* mainCamera = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(0.0f, 0.0f, 20.0f));
	mainCamera->AddComponent(new PizzaBox::Camera(PizzaBox::ViewportRect::fullScreen, PizzaBox::Camera::RenderMode::Perspective));
	//mainCamera->AddComponent(new PizzaBox::AudioListener());  

	// UI
	PizzaBox::UISet* uiSet = new PizzaBox::UISet("UI");
	auto Logo = new PizzaBox::ImageUI("Logo", "Logo", PizzaBox::Rect(0.0f, 0.0f, 1.0f, 1.0f));
	uiSet->elements.push_back(Logo);
	PizzaBox::UIManager::AddSet(uiSet);
	PizzaBox::UIManager::EnableSet("UI");

	PizzaBox::GameObject* God = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(0.0f, 0.0f, 0.0f));
	God->AddComponent(new LogoManager(Logo, 5.0f, 1.0f));
	
	return true;
}

void LogoScene::Destroy() {
	for (PizzaBox::GameObject* go : gameObjectList) {
		go->Destroy();
		delete go;
		go = nullptr;
	}

	gameObjectList.clear();
	gameObjectList.shrink_to_fit();

	if (sky != nullptr) {
		sky->Destroy();
		delete sky;
		sky = nullptr;
	}
}