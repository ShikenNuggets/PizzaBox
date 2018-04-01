#include "SolarScene.h"

//Engine includes
	#include <Core\Time.h>

	//componets includes
	#include <Graphics/Camera.h>
	#include <Graphics/MeshRender.h>
	#include <Physic/Rigidbody.h>

//scripts includes
#include "../Scripts/CharacterController.h"
#include "../Scripts/TrackballControlled.h"
#include "../Scripts/SolarSystem.h"

using namespace GamePackage;

SolarScene::SolarScene() : Scene() {
}

SolarScene::~SolarScene() {
}

bool SolarScene::Initialize() {
	//PizzaBox::Time::SetTimeScale(5.0f);

	//Create all GameObjects for this scene
	PizzaBox::GameObject* mainCamera = new PizzaBox::GameObject();
	gameObjectList.push_back(mainCamera);
	mainCamera->GetTransform()->SetPosition(0.0f, 0.0f, 560.0f);				//z can see neptune 560.0f
	mainCamera->AddComponent(new PizzaBox::Camera());
	mainCamera->GetComponent<PizzaBox::Camera>()->SetRenderMode(PizzaBox::Camera::RenderMode::Perspective);
	mainCamera->AddComponent(new CharacterController());
	
	//Solar Controller - controls the gravity
	PizzaBox::GameObject* solarController = new PizzaBox::GameObject();
	gameObjectList.push_back(solarController);
	solarController->AddComponent(new SolarSystem());

	//Sun
	PizzaBox::GameObject* sun = new PizzaBox::GameObject();
	gameObjectList.push_back(sun);
	solarController->GetComponent<SolarSystem>()->planets.push_back(sun);
	sun->AddComponent(new PizzaBox::Rigidbody(1.989e+20f, false));
	sun->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 50.0f, 0.0f));

		PizzaBox::GameObject* sunModel = new PizzaBox::GameObject();
		sun->AddChild(sunModel);
		sunModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "SunTexture"));
		sunModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		sunModel->GetTransform()->SetScale(PizzaBox::Vector3(5.0f, 5.0f, 5.0f));
	
	//Mercury
	PizzaBox::GameObject* mercury = new PizzaBox::GameObject();
	gameObjectList.push_back(mercury);
	solarController->GetComponent<SolarSystem>()->planets.push_back(mercury);
	mercury->AddComponent(new PizzaBox::Rigidbody(3.285e+13f, false));
	mercury->GetTransform()->SetPosition(PizzaBox::Vector3(5.91f, 0.0f, 0.0f));
	mercury->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 5.2f, 0.0f));
	mercury->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(mercury->GetTransform()->GetUp() * 0.409212f * 30);

		PizzaBox::GameObject* mercuryModel = new PizzaBox::GameObject();
		mercury->AddChild(mercuryModel);
		mercuryModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "MercuryTexture"));
		mercuryModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		mercuryModel->GetTransform()->SetScale(PizzaBox::Vector3(0.6f, 0.6f, 0.6f));

	
	//Venus
	PizzaBox::GameObject* venus = new PizzaBox::GameObject();
	gameObjectList.push_back(venus);
	solarController->GetComponent<SolarSystem>()->planets.push_back(venus);
	venus->AddComponent(new PizzaBox::Rigidbody(4.867e+14f, false));
	venus->GetTransform()->SetPosition(PizzaBox::Vector3(10.82f, 0.0f, 0.0f));
	venus->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 10.0f, 0.0f));
	venus->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(venus->GetTransform()->GetUp() * 0.3025848f * 30);

		PizzaBox::GameObject* venusModel = new PizzaBox::GameObject();
		venus->AddChild(venusModel);
		venusModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "VenusTexture"));
		venusModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		venusModel->GetTransform()->SetScale(PizzaBox::Vector3(1.0f, 1.0f, 1.0f));

	//Earth
	PizzaBox::GameObject* earth = new PizzaBox::GameObject();
	gameObjectList.push_back(earth);
	solarController->GetComponent<SolarSystem>()->planets.push_back(earth);
	earth->AddComponent(new PizzaBox::Rigidbody(5.972e+14, false));
	earth->GetTransform()->SetPosition(PizzaBox::Vector3(14.96f, 0.0f, 0.0f));
	earth->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 50.0f, 0.0f));
	earth->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(earth->GetTransform()->GetUp() * 0.2592f * 30);
	
		PizzaBox::GameObject* earthModel = new PizzaBox::GameObject();
		earth->AddChild(earthModel);
		earthModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "EarthTexture"));
		earthModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		earthModel->GetTransform()->SetScale(PizzaBox::Vector3(1.2f, 1.2f, 1.2f));
	
	//Mars
	PizzaBox::GameObject* mars = new PizzaBox::GameObject();
	gameObjectList.push_back(mars);
	solarController->GetComponent<SolarSystem>()->planets.push_back(mars);
	mars->AddComponent(new PizzaBox::Rigidbody(6.39e+13f, false));
	mars->GetTransform()->SetPosition(PizzaBox::Vector3(22.79f, 0.0f, 0.0f));
	mars->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 46.0f, 0.0f));
	mars->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(mars->GetTransform()->GetUp() * 0.2084904f * 30);

		PizzaBox::GameObject* marsModel = new PizzaBox::GameObject();
		mars->AddChild(marsModel);
		marsModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "MarsTexture"));
		marsModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		marsModel->GetTransform()->SetScale(PizzaBox::Vector3(0.8f, 0.8f, 0.8f));

	//Jupiter
	PizzaBox::GameObject* jupiter = new PizzaBox::GameObject();
	gameObjectList.push_back(jupiter);
	solarController->GetComponent<SolarSystem>()->planets.push_back(jupiter);
	jupiter->AddComponent(new PizzaBox::Rigidbody(1.898e+17f, false));
	jupiter->GetTransform()->SetPosition(PizzaBox::Vector3(77.85f, 0.0f, 0.0f));
	jupiter->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 100.0f, 0.0f));
	jupiter->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(jupiter->GetTransform()->GetUp() * 0.1129224f * 30);

		PizzaBox::GameObject* jupiterModel = new PizzaBox::GameObject();
		jupiter->AddChild(jupiterModel);
		jupiterModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "JupiterTexture"));
		jupiterModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		jupiterModel->GetTransform()->SetScale(PizzaBox::Vector3(3.5f, 3.5f, 3.5f));

	//Saturn
	PizzaBox::GameObject* saturn = new PizzaBox::GameObject();
	gameObjectList.push_back(saturn);
	solarController->GetComponent<SolarSystem>()->planets.push_back(saturn);
	saturn->AddComponent(new PizzaBox::Rigidbody(5.683e+16f, false));
	saturn->GetTransform()->SetPosition(PizzaBox::Vector3(142.9f, 0.0f, 0.0f));
	saturn->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 70.0f, 0.0f));
	saturn->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(saturn->GetTransform()->GetUp() * 0.0835704f * 30);

		PizzaBox::GameObject* saturnModel = new PizzaBox::GameObject();
		saturn->AddChild(saturnModel);
		saturnModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "SaturnTexture"));
		saturnModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		saturnModel->GetTransform()->SetScale(PizzaBox::Vector3(3.2f, 3.2f, 3.2f));

	//Uranus
	PizzaBox::GameObject* uranus = new PizzaBox::GameObject();
	gameObjectList.push_back(uranus);
	solarController->GetComponent<SolarSystem>()->planets.push_back(uranus);
	uranus->AddComponent(new PizzaBox::Rigidbody(8.681e+15f, false));
	uranus->GetTransform()->SetPosition(PizzaBox::Vector3(287.1f, 0.0f, 0.0f));
	uranus->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 60.0f, 0.0f));
	uranus->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(uranus->GetTransform()->GetUp() * 0.0590568f * 30);

		PizzaBox::GameObject* uranusModel = new PizzaBox::GameObject();
		uranus->AddChild(uranusModel);
		uranusModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "UranusTexture"));
		uranusModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		uranusModel->GetTransform()->SetScale(PizzaBox::Vector3(3.0f, 3.0f, 3.0f));

	//Neptune
	PizzaBox::GameObject* neptune = new PizzaBox::GameObject();
	gameObjectList.push_back(neptune);
	solarController->GetComponent<SolarSystem>()->planets.push_back(neptune);
	neptune->AddComponent(new PizzaBox::Rigidbody(1.024e+16f, false));
	neptune->GetTransform()->SetPosition(PizzaBox::Vector3(449.5f, 0.0f, 0.0f));
	neptune->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 65.0f, 0.0f));
	neptune->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(neptune->GetTransform()->GetUp() * 0.047328f * 30);
		
		PizzaBox::GameObject* neptuneModel = new PizzaBox::GameObject();
		neptune->AddChild(neptuneModel);
		neptuneModel->AddComponent(new PizzaBox::MeshRender("SphereModel", "NeptuneTexture"));
		neptuneModel->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		neptuneModel->GetTransform()->SetScale(PizzaBox::Vector3(3.0f, 3.0f, 3.0f));


	//Initialize all GameObjects
	for (PizzaBox::GameObject* go : gameObjectList) {
		go->Initialize();
	}

	return true;
}


void SolarScene::Destroy() {
	for (PizzaBox::GameObject* go : gameObjectList) {
		go->Destroy();
		delete go;
		go = nullptr;
	}

	gameObjectList.clear();
	gameObjectList.shrink_to_fit();
}


/*
{

	bool SolarScene::Initialize() {
		PizzaBox::Time::SetTimeScale(1.0f);

		//Create all GameObjects for this scene
		PizzaBox::GameObject* mainCamera = new PizzaBox::GameObject();
		gameObjectList.push_back(mainCamera);
		mainCamera->GetTransform()->SetPosition(0.0f, 0.0f, 50.0f);				//z can see neptune 560.0f
		mainCamera->AddComponent(new PizzaBox::Camera());
		mainCamera->GetComponent<PizzaBox::Camera>()->SetRenderMode(PizzaBox::Camera::RenderMode::Perspective);
		mainCamera->AddComponent(new CharacterController());

		//Solar Controller - controls the gravity
		PizzaBox::GameObject* solarController = new PizzaBox::GameObject();
		gameObjectList.push_back(solarController);
		solarController->AddComponent(new SolarSystem());

		//Sun
		PizzaBox::GameObject* sun = new PizzaBox::GameObject();
		gameObjectList.push_back(sun);
		solarController->GetComponent<SolarSystem>()->planets.push_back(sun);
		sun->AddComponent(new PizzaBox::MeshRender("SphereModel", "SunTexture"));
		sun->AddComponent(new PizzaBox::Rigidbody(1.989e+20f, false));							//334672.021419f   40.0f
		sun->GetTransform()->SetPosition(PizzaBox::Vector3(0.0f, 0.0f, 0.0f));
		sun->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 50.0f, 0.0f));
		sun->GetTransform()->SetScale(PizzaBox::Vector3(5.0f, 5.0f, 5.0f));

		//Mercury
		PizzaBox::GameObject* mercury = new PizzaBox::GameObject();
		gameObjectList.push_back(mercury);
		solarController->GetComponent<SolarSystem>()->planets.push_back(mercury);
		mercury->AddComponent(new PizzaBox::MeshRender("SphereModel", "MercuryTexture"));
		mercury->AddComponent(new PizzaBox::Rigidbody(3.285e+13f, false));
		mercury->GetTransform()->SetPosition(PizzaBox::Vector3(5.91f, 0.0f, 0.0f));
		mercury->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 5.2f, 0.0f));
		mercury->GetTransform()->SetScale(PizzaBox::Vector3(0.6f, 0.6f, 0.6f));
		mercury->GetTransform()->SetRotation(90.0f, 0.0f, 0.0f);
		mercury->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(mercury->GetTransform()->GetForward() * 0.409212f);

		//Venus
		PizzaBox::GameObject* venus = new PizzaBox::GameObject();
		gameObjectList.push_back(venus);
		solarController->GetComponent<SolarSystem>()->planets.push_back(venus);
		venus->AddComponent(new PizzaBox::MeshRender("SphereModel", "VenusTexture"));
		venus->AddComponent(new PizzaBox::Rigidbody(4.867e+14f, false));
		venus->GetTransform()->SetPosition(PizzaBox::Vector3(10.82f, 0.0f, 0.0f));
		venus->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 5.0f, 0.0f));
		venus->GetTransform()->SetScale(PizzaBox::Vector3(1.0f, 1.0f, 1.0f));
		venus->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		venus->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(venus->GetTransform()->GetForward() * 0.3025848f);

		//Earth
		PizzaBox::GameObject* earth = new PizzaBox::GameObject();
		gameObjectList.push_back(earth);
		solarController->GetComponent<SolarSystem>()->planets.push_back(earth);
		earth->AddComponent(new SolarSystem());
		earth->AddComponent(new PizzaBox::MeshRender("SphereModel", "EarthTexture"));
		earth->AddComponent(new PizzaBox::Rigidbody(5.972e+14, false));
		earth->GetTransform()->SetPosition(PizzaBox::Vector3(14.96f, 0.0f, 0.0f));
		earth->GetTransform()->SetRotation(PizzaBox::Euler(-90.0f, 0.0f, 0.0f));
		earth->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 50.0f));
		earth->GetTransform()->SetScale(PizzaBox::Vector3(1.2f, 1.2f, 1.2f));
		earth->GetTransform()->SetRotation(-90.0f, 0.0f, 0.0f);
		earth->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(venus->GetTransform()->GetForward() * 0.2592f);

		//PizzaBox::GameObject* moon = new PizzaBox::GameObject();
		//gameObjectList.push_back(moon);
		//earth->GetComponent<SolarSystem>()->planets.push_back(moon);
		//sun->GetComponent<SolarSystem>()->planets.push_back(moon);
		//moon->AddComponent(new PizzaBox::MeshRender("SphereModel"));
		//moon->AddComponent(new PizzaBox::Rigidbody(0.012f, false));
		//moon->GetTransform()->SetPosition(earth->GetTransform()->GetPosition().x +  0.03844f, earth->GetTransform()->GetPosition().y - 2.0f, 0.0f);
		//moon->GetTransform()->SetScale(0.35f, 0.35f, 0.35f);
		//moon->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 40.0f));
		//moon->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 1.0f, 0.0f));


		//Mars
		PizzaBox::GameObject* mars = new PizzaBox::GameObject();
		gameObjectList.push_back(mars);
		solarController->GetComponent<SolarSystem>()->planets.push_back(mars);
		mars->AddComponent(new PizzaBox::MeshRender("SphereModel", "MarsTexture"));
		mars->AddComponent(new PizzaBox::Rigidbody(6.39e+13f, false));
		mars->GetTransform()->SetPosition(PizzaBox::Vector3(22.79f, 0.0f, 0.0f));
		mars->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 46.0f, 0.0f));
		mars->GetTransform()->SetScale(PizzaBox::Vector3(0.8f, 0.8f, 0.8f));
		mars->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

		//for(int i = 0; i < 2; i++){
		//	PizzaBox::GameObject* moons = new PizzaBox::GameObject();
		//	gameObjectList.push_back(moons);
		//	mars->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	//sun->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	moons->AddComponent(new PizzaBox::MeshRender("SphereModel"));
		//	moons->AddComponent(new PizzaBox::Rigidbody(10, false));
		//	moons->GetTransform()->SetPosition(mars->GetTransform()->GetPosition().x + i * 4.5f, mars->GetTransform()->GetPosition().y + i * 2, 0.0f);
		//	moons->GetTransform()->SetScale(0.35f, 0.35f, 0.35f);
		//	moons->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 40.0f));
		//	moons->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(-0.2f, 0.4f, 0.0f));
		//}

		//Jupiter
		PizzaBox::GameObject* jupiter = new PizzaBox::GameObject();
		gameObjectList.push_back(jupiter);
		solarController->GetComponent<SolarSystem>()->planets.push_back(jupiter);
		jupiter->AddComponent(new PizzaBox::MeshRender("SphereModel", "JupiterTexture"));
		jupiter->AddComponent(new PizzaBox::Rigidbody(1.898e+17f, false));
		jupiter->GetTransform()->SetPosition(PizzaBox::Vector3(77.85f, 0.0f, 0.0f));
		jupiter->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 100.0f, 0.0f));
		jupiter->GetTransform()->SetScale(PizzaBox::Vector3(3.5f, 3.5f, 3.5f));
		jupiter->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

		//for (int i = 0; i < 69; i++) {
		//	PizzaBox::GameObject* moons = new PizzaBox::GameObject();
		//	gameObjectList.push_back(moons);
		//	jupiter->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	//sun->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	moons->AddComponent(new PizzaBox::MeshRender("SphereModel"));
		//	moons->AddComponent(new PizzaBox::Rigidbody(10, false));
		//	moons->GetTransform()->SetPosition(jupiter->GetTransform()->GetPosition().x + i * 4.5f, jupiter->GetTransform()->GetPosition().y + i * 2, 0.0f);
		//	moons->GetTransform()->SetScale(0.35f, 0.35f, 0.35f);
		//	moons->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 40.0f));
		//	moons->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(-0.2f, 0.4f, 0.0f));
		//}

		//Saturn
		PizzaBox::GameObject* saturn = new PizzaBox::GameObject();
		gameObjectList.push_back(saturn);
		solarController->GetComponent<SolarSystem>()->planets.push_back(saturn);
		saturn->AddComponent(new PizzaBox::MeshRender("SphereModel", "SaturnTexture"));
		saturn->AddComponent(new PizzaBox::Rigidbody(5.683e+16f, false));
		saturn->GetTransform()->SetPosition(PizzaBox::Vector3(142.9f, 0.0f, 0.0f));
		saturn->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 70.0f, 0.0f));
		saturn->GetTransform()->SetScale(PizzaBox::Vector3(3.2f, 3.2f, 3.2f));
		saturn->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

		//for (int i = 0; i < 62; i++) {
		//	PizzaBox::GameObject* moons = new PizzaBox::GameObject();
		//	gameObjectList.push_back(moons);
		//	saturn->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	//sun->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	moons->AddComponent(new PizzaBox::MeshRender("SphereModel"));
		//	moons->AddComponent(new PizzaBox::Rigidbody(10, false));
		//	moons->GetTransform()->SetPosition(saturn->GetTransform()->GetPosition().x + i * 4.5f, saturn->GetTransform()->GetPosition().y + i * 2, 0.0f);
		//	moons->GetTransform()->SetScale(0.35f, 0.35f, 0.35f);
		//	moons->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 40.0f));
		//	moons->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(-0.2f, 0.4f, 0.0f));
		//}

		//Uranus
		PizzaBox::GameObject* uranus = new PizzaBox::GameObject();
		gameObjectList.push_back(uranus);
		solarController->GetComponent<SolarSystem>()->planets.push_back(uranus);
		uranus->AddComponent(new PizzaBox::MeshRender("SphereModel", "UranusTexture"));
		uranus->AddComponent(new PizzaBox::Rigidbody(8.681e+15f, false));
		uranus->GetTransform()->SetPosition(PizzaBox::Vector3(287.1f, 0.0f, 0.0f));
		uranus->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 60.0f, 0.0f));
		uranus->GetTransform()->SetScale(PizzaBox::Vector3(3.0f, 3.0f, 3.0f));
		uranus->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

		//for (int i = 0; i < 27; i++) {
		//	PizzaBox::GameObject* moons = new PizzaBox::GameObject();
		//	gameObjectList.push_back(moons);
		//	uranus->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	//sun->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	moons->AddComponent(new PizzaBox::MeshRender("SphereModel"));
		//	moons->AddComponent(new PizzaBox::Rigidbody(10, false));
		//	moons->GetTransform()->SetPosition(uranus->GetTransform()->GetPosition().x + i * 4.5f, uranus->GetTransform()->GetPosition().y + i * 2, 0.0f);
		//	moons->GetTransform()->SetScale(0.35f, 0.35f, 0.35f);
		//	moons->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 40.0f));
		//	moons->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(-0.2f, 0.4f, 0.0f));
		//}

		//Neptune
		PizzaBox::GameObject* neptune = new PizzaBox::GameObject();
		gameObjectList.push_back(neptune);
		solarController->GetComponent<SolarSystem>()->planets.push_back(neptune);
		neptune->AddComponent(new PizzaBox::MeshRender("SphereModel", "NeptuneTexture"));
		neptune->AddComponent(new PizzaBox::Rigidbody(1.024e+16f, false));
		neptune->GetTransform()->SetPosition(PizzaBox::Vector3(449.5f, 0.0f, 0.0f));
		neptune->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 65.0f, 0.0f));
		neptune->GetTransform()->SetScale(PizzaBox::Vector3(3.0f, 3.0f, 3.0f));
		neptune->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

		//for (int i = 0; i < 14; i++) {
		//	PizzaBox::GameObject* moons = new PizzaBox::GameObject();
		//	gameObjectList.push_back(moons);
		//	neptune->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	//sun->GetComponent<SolarSystem>()->planets.push_back(moons);
		//	moons->AddComponent(new PizzaBox::MeshRender("SphereModel"));
		//	moons->AddComponent(new PizzaBox::Rigidbody(10, false));
		//	moons->GetTransform()->SetPosition(neptune->GetTransform()->GetPosition().x + i * 4.5f, neptune->GetTransform()->GetPosition().y + i * 2, 0.0f);
		//	moons->GetTransform()->SetScale(0.35f, 0.35f, 0.35f);
		//	moons->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 40.0f));
		//	moons->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(-0.2f, 0.4f, 0.0f));
		//}


		//Initialize all GameObjects
		for (PizzaBox::GameObject* go : gameObjectList) {
			go->Initialize();
		}

		return true;
	}
}


*/