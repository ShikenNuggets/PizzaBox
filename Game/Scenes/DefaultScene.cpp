#include "DefaultScene.h"

#include <Audio/AudioListener.h>
#include <Audio/AudioSource.h>
#include <Graphics/Camera.h>
#include <Graphics/Models/MeshRender.h>
#include <Graphics/Sky/SkyBox.h>
#include <Physics/Rigidbody.h>
#include <Physics/Collider.h>

#include "../Scripts/CharacterController.h"
#include "../Scripts/TrackballControlled.h"

using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){
}

bool DefaultScene::Initialize(){
	SetSky(new PizzaBox::SkyBox("LakeSkybox"));

	//Create all GameObjects for this scene
	PizzaBox::GameObject* mainCamera = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(0.0f, 0.0f, 20.0f));
	mainCamera->AddComponent(new PizzaBox::Camera(PizzaBox::ViewportRect::fullScreen, PizzaBox::Camera::RenderMode::Perspective));
	mainCamera->AddComponent(new PizzaBox::AudioListener());
	mainCamera->AddComponent(new CharacterController());
	mainCamera->AddComponent(new TrackballControlled());

	auto dirLight = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(), PizzaBox::Euler(-35.0f, 12.0f, 0.0f));
	dirLight->AddComponent(new PizzaBox::DirectionalLight(2.0f));

	PizzaBox::GameObject* cube = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(0.0f, 0.0f, -20.0f));
	cube->AddComponent(new PizzaBox::MeshRender("SkullModel", "SkullTexture"));
	cube->AddComponent(new PizzaBox::Collider(new PizzaBox::BoxCollider(cube->GetTransform()->GlobalScale())));
	auto rb = new PizzaBox::Rigidbody(1.0f, false);
	rb->LinearImpulse(PizzaBox::Vector3(-500.0f, 0.0f, 0.0f));
	cube->AddComponent(rb);

	PizzaBox::GameObject* cubeRight = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(10.0f, 0.0f, -20.0f), PizzaBox::Euler(), PizzaBox::Vector3(1.0f, 5.0f, 5.0f));
	cubeRight->AddComponent(new PizzaBox::MeshRender("CubeModel", "MarsTexture"));
	cubeRight->AddComponent(new PizzaBox::Collider(new PizzaBox::BoxCollider(cubeRight->GetTransform()->GlobalScale())));
	cubeRight->SetStatic(true);

	PizzaBox::GameObject* cubeLeft = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(-10.0f, 0.0f, -20.0f), PizzaBox::Euler(), PizzaBox::Vector3(1.0f, 5.0f, 5.0f));
	cubeLeft->AddComponent(new PizzaBox::MeshRender("CubeModel", "MarsTexture"));
	cubeLeft->AddComponent(new PizzaBox::Collider(new PizzaBox::BoxCollider(cubeLeft->GetTransform()->GlobalScale())));
	cubeLeft->SetStatic(true);

	PizzaBox::GameObject* floor = CreateObject<PizzaBox::GameObject>(PizzaBox::Vector3(0.0f, -10.0f, 0.0f), PizzaBox::Euler(), PizzaBox::Vector3(32.0f, 0.01f, 32.0f));
	floor->AddComponent(new PizzaBox::MeshRender("CubeModel", "EarthTexture"));

	return true;
}

void DefaultScene::Destroy(){
	Scene::Destroy();
}