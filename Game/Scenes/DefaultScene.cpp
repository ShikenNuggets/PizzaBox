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


using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){
}

bool DefaultScene::Initialize(){ 
	SetSky(new PizzaBox::SkyBox("LakeSkybox", "SkyBoxShader", 1000.0f));

	//Create all GameObjects for this scene
	PizzaBox::GameObject* mainCamera = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(0.0f, 0.0f, 20.0f));
	mainCamera->AddComponent(new PizzaBox::Camera(PizzaBox::ViewportRect::fullScreen, PizzaBox::Camera::RenderMode::Perspective));
	mainCamera->AddComponent(new PizzaBox::AudioListener());
	mainCamera->AddComponent(new CharacterController());
	mainCamera->AddComponent(new TrackballControlled());

	auto dirLight = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(), PizzaBox::Euler(-35.0f, 12.0f, 0.0f));
	dirLight->AddComponent(new PizzaBox::DirectionalLight(2.0f));

	PizzaBox::GameObject* cube = new PizzaBox::GameObject();
	gameObjectList.push_back(cube);
	cube->GetTransform()->SetPosition(0.0f, 0.0f, -20.0f);
	cube->AddComponent(new PizzaBox::MeshRender("CubeModel", "DefaultTexture"));
	cube->AddComponent(new PizzaBox::Collider(cube->GetTransform()->GlobalScale()));
	auto rb = new PizzaBox::Rigidbody(1.0f, false);
	rb->Impulse(PizzaBox::Vector3(-5.0f, 0.0f, 0.0f));
	cube->AddComponent(rb);

	PizzaBox::GameObject* cubeRight = new PizzaBox::GameObject();
	gameObjectList.push_back(cubeRight);
	cubeRight->GetTransform()->SetPosition(10.0f, 0.0f, -20.0f);
	cubeRight->GetTransform()->SetScale(1.0f, 5.0f, 5.0f);
	cubeRight->AddComponent(new PizzaBox::MeshRender("CubeModel", "DefaultTexture"));
	cubeRight->AddComponent(new PizzaBox::Collider(cubeRight->GetTransform()->GlobalScale())); 
	 
	PizzaBox::GameObject* cubeLeft = new PizzaBox::GameObject();
	gameObjectList.push_back(cubeLeft);
	cubeLeft->GetTransform()->SetPosition(-10.0f, 0.0f, -20.0f);
	cubeLeft->GetTransform()->SetScale(1.0f, 5.0f, 5.0f);
	cubeLeft->AddComponent(new PizzaBox::MeshRender("CubeModel", "DefaultTexture"));
	cubeLeft->AddComponent(new PizzaBox::Collider(cubeLeft->GetTransform()->GlobalScale())); 
	 
	PizzaBox::GameObject* floor = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(0.0f, 0.0f, 0.0f), PizzaBox::Euler());
	floor->AddComponent(new PizzaBox::MeshRender("SphereModel", "EarthTexture"));

	return true;
}

void DefaultScene::Destroy(){
	Scene::Destroy();

	for(PizzaBox::GameObject* go : gameObjectList){
		go->Destroy();
		delete go;
		go = nullptr;
	}

	gameObjectList.clear();
	gameObjectList.shrink_to_fit();  
}