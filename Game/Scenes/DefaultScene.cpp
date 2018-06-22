#include "DefaultScene.h"

//Engine includes
	#include <Graphics/Sky/SkyBox.h>
	//componets includes
	#include <Graphics/Camera.h>
	#include <Graphics/MeshRender.h>
	#include <Physics/Rigidbody.h>
	#include <Audio/AudioListener.h>
	#include <Audio/AudioSource.h>
	#include "../Scripts/CharacterController.h"
	#include "../Scripts/TrackballControlled.h"
	#include <Physics/Collider.h>
	#include <Graphics\Lighting\LightSource.h>


using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){
}

bool DefaultScene::Initialize(){
	//Skybox
	sky = new PizzaBox::SkyBox("LakeSkybox", "SkyBoxShader", 1000.0f);
	sky->Initialize();

	//Create all GameObjects for this scene
	PizzaBox::GameObject* mainCamera = new PizzaBox::GameObject();
	gameObjectList.push_back(mainCamera);
	mainCamera->GetTransform()->SetPosition(0.0f, 0.0f, 20.0f);
	mainCamera->AddComponent(new PizzaBox::Camera());
	mainCamera->AddComponent(new PizzaBox::AudioListener());
	mainCamera->GetComponent<PizzaBox::Camera>()->SetRenderMode(PizzaBox::Camera::RenderMode::Perspective);
	mainCamera->AddComponent(new CharacterController());
	mainCamera->AddComponent(new TrackballControlled());

	PizzaBox::GameObject* cube = new PizzaBox::GameObject();
	gameObjectList.push_back(cube);
	cube->GetTransform()->SetPosition(0.0f, 0.0f, -20.0f);
	cube->AddComponent(new PizzaBox::MeshRender("CubeModel", "DefaultTexture"));
	cube->AddComponent(new PizzaBox::Collider(cube->GetTransform()->GlobalScale()));
	cube->AddComponent(new PizzaBox::Rigidbody(1.0f, false));

	cube->AddComponent(new PizzaBox::LightSource(PizzaBox::LightType::Directional));
	cube->GetComponent<PizzaBox::LightSource>()->SetParameters(PizzaBox::Vector3(0.3f, 0.3f, 0.3f), PizzaBox::Vector3(0.8f, 0.8f, 0.8f), PizzaBox::Vector3(1.0f, 1.0f, 1.0f));
	 
	cube->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(-5.0f, 0.0f, 0.0f));

	PizzaBox::GameObject* cubeRight = new PizzaBox::GameObject();
	gameObjectList.push_back(cubeRight);
	cubeRight->GetTransform()->SetPosition(10.0f, 0.0f, -20.0f);
	cubeRight->GetTransform()->SetScale(1.0f, 5.0f, 5.0f);
	cubeRight->AddComponent(new PizzaBox::MeshRender("CubeModel", "DefaultTexture"));
	cubeRight->AddComponent(new PizzaBox::Collider(cubeRight->GetTransform()->GlobalScale()));
	cubeRight->AddComponent(new PizzaBox::Rigidbody(1.0f, false));
	

	PizzaBox::GameObject* cubeLeft = new PizzaBox::GameObject();
	gameObjectList.push_back(cubeLeft);
	cubeLeft->GetTransform()->SetPosition(-10.0f, 0.0f, -20.0f);
	cubeLeft->GetTransform()->SetScale(1.0f, 5.0f, 5.0f);
	cubeLeft->AddComponent(new PizzaBox::MeshRender("CubeModel", "DefaultTexture"));
	cubeLeft->AddComponent(new PizzaBox::Collider(cubeLeft->GetTransform()->GlobalScale()));
	cubeLeft->AddComponent(new PizzaBox::Rigidbody(1.0f, false));

	//PizzaBox::GameObject* skull = new PizzaBox::GameObject();
	//gameObjectList.push_back(skull);
	//skull->GetTransform()->SetPosition(0.0f, 0.0f, -20.0f);
	//skull->AddComponent(new PizzaBox::MeshRender("SkullModel", "SkullTexture"));
	//skull->AddComponent(new PizzaBox::Rigidbody(1.0f, false));
	//skull->AddComponent(new PizzaBox::Collider(skull->GetTransform()->GlobalScale()));
	//skull->AddComponent(new CharacterController());
	////skull->AddComponent(new TrackballControlled());

	//	PizzaBox::GameObject* leftEye = new PizzaBox::GameObject();
	//	skull->AddChild(leftEye);
	//	leftEye->AddComponent(new PizzaBox::MeshRender("SphereModel", "EyeTexture"));
	//	leftEye->GetTransform()->SetPosition(0.55f, 0.25f, 0.85f);
	//	leftEye->GetTransform()->SetRotation(0.0f, -80.0f, 0.0f);
	//	leftEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);

	//	PizzaBox::GameObject* rightEye = new PizzaBox::GameObject();
	//	skull->AddChild(rightEye);
	//	rightEye->AddComponent(new PizzaBox::MeshRender("SphereModel", "EyeTexture"));
	//	rightEye->GetTransform()->SetPosition(-0.55f, 0.25f, 0.85f);
	//	rightEye->GetTransform()->SetRotation(0.0f, -100.0f, 0.0f);
	//	rightEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);

	PizzaBox::GameObject* floor = new PizzaBox::GameObject();
	gameObjectList.push_back(floor);
	floor->GetTransform()->SetPosition(0.0f, -10.0f, 0.0f);
	floor->GetTransform()->SetScale(32.0f, 0.01f, 32.0f);
	floor->AddComponent(new PizzaBox::MeshRender("CubeModel", "EarthTexture"));

	//Initialize all GameObjects
	for(PizzaBox::GameObject* go : gameObjectList){
		go->Initialize();
	}

	return true;
}

void DefaultScene::Destroy(){
	for(PizzaBox::GameObject* go : gameObjectList){
		go->Destroy();
		delete go;
		go = nullptr;
	}

	gameObjectList.clear();
	gameObjectList.shrink_to_fit();

	if(sky != nullptr){
		sky->Destroy();
		delete sky;
		sky = nullptr;
	}
}