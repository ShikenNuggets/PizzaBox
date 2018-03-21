#include "DefaultScene.h"

#include "../Engine/Graphics/Camera.h"
#include "../Engine/Graphics/MeshRender.h"
#include "../Engine/Physic/Rigidbody.h"
#include "../Engine/Audio/AudioListener.h"
#include "../Engine/Audio/AudioSource.h"
#include "Scripts/CharacterController.h"
#include "Scripts/TrackballControlled.h"

using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){
}

bool DefaultScene::Initialize(){
	//Create all GameObjects for this scene
	Vault::GameObject* mainCamera = new Vault::GameObject();
	gameObjectList.push_back(mainCamera);
	mainCamera->GetTransform()->SetPosition(0.0f, 0.0f, 30.0f);
	mainCamera->AddComponent(new Vault::Camera());
	mainCamera->AddComponent(new Vault::AudioListener());
	mainCamera->GetComponent<Vault::Camera>()->SetRenderMode(Vault::Camera::RenderMode::Perspective);
	mainCamera->AddComponent(new CharacterController());
	//mainCamera->AddComponent(new TrackballControlled());


	Vault::GameObject* skull = new Vault::GameObject();
	//gameObjectList.push_back(skull);
	mainCamera->AddChild(skull);
	skull->GetTransform()->SetPosition(0.0f, 0.0f, -20.0f);
	skull->AddComponent(new Vault::MeshRender("SkullModel", "SkullTexture"));
	//skull->AddComponent(new CharacterController());
	skull->AddComponent(new TrackballControlled());

		Vault::GameObject* leftEye = new Vault::GameObject();
		skull->AddChild(leftEye);
		leftEye->AddComponent(new Vault::MeshRender("SphereModel", "EyeTexture"));
		leftEye->GetTransform()->SetPosition(0.55f, 0.25f, 0.85f);
		leftEye->GetTransform()->SetRotation(0.0f, -80.0f, 0.0f);
		leftEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);
		
		Vault::GameObject* rightEye = new Vault::GameObject();
		skull->AddChild(rightEye);
		rightEye->AddComponent(new Vault::MeshRender("SphereModel", "EyeTexture"));
		rightEye->GetTransform()->SetPosition(-0.55f, 0.25f, 0.85f);
		rightEye->GetTransform()->SetRotation(0.0f, -100.0f, 0.0f);
		rightEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);

	Vault::GameObject* floor = new Vault::GameObject();
	gameObjectList.push_back(floor);
	floor->GetTransform()->SetPosition(0.0f, -10.0f, 0.0f);
	floor->GetTransform()->SetScale(32.0f, 0.01f, 32.0f);
	floor->AddComponent(new Vault::MeshRender("CubeModel", "EarthTexture"));
	
	/*for(int i = 0; i < 128; i++){
		Vault::GameObject* skullLoop = new Vault::GameObject();
		gameObjectList.push_back(skullLoop);
		skullLoop->GetTransform()->SetPosition( i % 5 * 20.0f, i * 2.7f, i % 7 * 5.2f);
		skullLoop->AddComponent(new Vault::MeshRender("SkullModel", "SkullTexture"));
		skullLoop->AddComponent(new Vault::Rigidbody(10));
		skullLoop->AddComponent(new TrackballControlled());
		skullLoop->AddComponent(new CharacterController());
			Vault::GameObject* leftEye = new Vault::GameObject();
			skullLoop->AddChild(leftEye);
			leftEye->AddComponent(new Vault::MeshRender("SphereModel", "EyeTexture"));
			leftEye->GetTransform()->SetPosition(0.55f, 0.25f, 0.85f);
			leftEye->GetTransform()->SetRotation(0.0f, -80.0f, 0.0f);
			leftEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);

			Vault::GameObject* rightEye = new Vault::GameObject();
			skullLoop->AddChild(rightEye);
			rightEye->AddComponent(new Vault::MeshRender("SphereModel", "EyeTexture"));
			rightEye->GetTransform()->SetPosition(-0.55f, 0.25f, 0.85f);
			rightEye->GetTransform()->SetRotation(0.0f, -100.0f, 0.0f);
			rightEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);
	}*/

	//Initialize all GameObjects
	for(Vault::GameObject* go : gameObjectList){
		go->Initialize();
	}

	return true;
}

void DefaultScene::Destroy(){
	for(Vault::GameObject* go : gameObjectList){
		go->Destroy();
		delete go;
		go = nullptr;
	}

	gameObjectList.clear();
	gameObjectList.shrink_to_fit();
}