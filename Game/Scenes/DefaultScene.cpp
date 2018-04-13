#include "DefaultScene.h"

#include <Graphics/Camera.h>
#include <Graphics/MeshRender.h>
#include <Physic/Rigidbody.h>
#include <Audio/AudioListener.h>
#include <Audio/AudioSource.h>
#include "../Scripts/CharacterController.h"
#include "../Scripts/TrackballControlled.h"
#include <Graphics\SkyComponents\SkyBox.h>

using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){
}

bool DefaultScene::Initialize(){
	//skybox
	sky = new PizzaBox::SkyBox("LakeSkybox");
	sky->Initialize(1000.f,"SkyBoxShader");

	//Create all GameObjects for this scene
	PizzaBox::GameObject* mainCamera = new PizzaBox::GameObject();
	gameObjectList.push_back(mainCamera);
	mainCamera->GetTransform()->SetPosition(0.0f, 0.0f, 10.0f);
	mainCamera->AddComponent(new PizzaBox::Camera());
	mainCamera->AddComponent(new PizzaBox::AudioListener());
	mainCamera->GetComponent<PizzaBox::Camera>()->SetRenderMode(PizzaBox::Camera::RenderMode::Perspective);
	//mainCamera->AddComponent(new CharacterController());
	mainCamera->AddComponent(new TrackballControlled());



	PizzaBox::GameObject* skull = new PizzaBox::GameObject();
	gameObjectList.push_back(skull);
	//mainCamera->AddChild(skull);
	skull->GetTransform()->SetPosition(0.0f, 0.0f, -20.0f);
	skull->AddComponent(new PizzaBox::MeshRender("SkullModel", "SkullTexture"));
	skull->AddComponent(new PizzaBox::Rigidbody(1.0f, false));
	//skull->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(50.0f, 0.0f, 0.0f));
	//skull->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(10.0f, 0.0f, 0.0f));
	skull->AddComponent(new CharacterController());
	//skull->AddComponent(new TrackballControlled());

		PizzaBox::GameObject* leftEye = new PizzaBox::GameObject();
		skull->AddChild(leftEye);
		leftEye->AddComponent(new PizzaBox::MeshRender("SphereModel", "EyeTexture"));
		leftEye->GetTransform()->SetPosition(0.55f, 0.25f, 0.85f);
		leftEye->GetTransform()->SetRotation(0.0f, -80.0f, 0.0f);
		leftEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);

		PizzaBox::GameObject* rightEye = new PizzaBox::GameObject();
		skull->AddChild(rightEye);
		rightEye->AddComponent(new PizzaBox::MeshRender("SphereModel", "EyeTexture"));
		rightEye->GetTransform()->SetPosition(-0.55f, 0.25f, 0.85f);
		rightEye->GetTransform()->SetRotation(0.0f, -100.0f, 0.0f);
		rightEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);

	//PizzaBox::GameObject* skull = new PizzaBox::GameObject();
	//gameObjectList.push_back(skull);
	////mainCamera->AddChild(skull);
	//skull->GetTransform()->SetPosition(0.0f, 0.0f, -20.0f);
	//skull->AddComponent(new PizzaBox::MeshRender("SkullModel", "SkullTexture"));
	//skull->AddComponent(new CharacterController());
	////skull->AddComponent(new TrackballControlled());

	//	PizzaBox::GameObject* leftEye = new PizzaBox::GameObject();
	//	skull->AddChild(leftEye);
	//	leftEye->AddComponent(new PizzaBox::MeshRender("SphereModel", "EyeTexture"));
	//	leftEye->GetTransform()->SetPosition(0.55f, 0.25f, 0.85f);
	//	leftEye->GetTransform()->SetRotation(0.0f, -80.0f, 0.0f);
	//	leftEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);
	//	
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
	floor->AddComponent(new PizzaBox::MeshRender("CubeModel", "EarthTexture"));*/
	
	/*for(int i = 0; i < 128; i++){
		PizzaBox::GameObject* skullLoop = new PizzaBox::GameObject();
		gameObjectList.push_back(skullLoop);
		skullLoop->GetTransform()->SetPosition( i % 5 * 20.0f, i * 2.7f, i % 7 * 5.2f);
		skullLoop->AddComponent(new PizzaBox::MeshRender("SkullModel", "SkullTexture"));
		skullLoop->AddComponent(new PizzaBox::Rigidbody(10));
		skullLoop->AddComponent(new TrackballControlled());
		skullLoop->AddComponent(new CharacterController());
			PizzaBox::GameObject* leftEye = new PizzaBox::GameObject();
			skullLoop->AddChild(leftEye);
			leftEye->AddComponent(new PizzaBox::MeshRender("SphereModel", "EyeTexture"));
			leftEye->GetTransform()->SetPosition(0.55f, 0.25f, 0.85f);
			leftEye->GetTransform()->SetRotation(0.0f, -80.0f, 0.0f);
			leftEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);

			PizzaBox::GameObject* rightEye = new PizzaBox::GameObject();
			skullLoop->AddChild(rightEye);
			rightEye->AddComponent(new PizzaBox::MeshRender("SphereModel", "EyeTexture"));
			rightEye->GetTransform()->SetPosition(-0.55f, 0.25f, 0.85f);
			rightEye->GetTransform()->SetRotation(0.0f, -100.0f, 0.0f);
			rightEye->GetTransform()->SetScale(0.35f, 0.35f, 0.3f);
	}*/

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

	sky->Destroy();
	delete sky;
	sky = nullptr;
}