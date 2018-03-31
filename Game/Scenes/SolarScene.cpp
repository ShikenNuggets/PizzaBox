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
	PizzaBox::Time::SetTimeScale(2.0f);

	//Create all GameObjects for this scene
	PizzaBox::GameObject* mainCamera = new PizzaBox::GameObject();
	gameObjectList.push_back(mainCamera);
	mainCamera->GetTransform()->SetPosition(0.0f, 0.0f, 100.0f);
	mainCamera->AddComponent(new PizzaBox::Camera());
	mainCamera->GetComponent<PizzaBox::Camera>()->SetRenderMode(PizzaBox::Camera::RenderMode::Perspective);
	mainCamera->AddComponent(new CharacterController());
	
	//Sun
	PizzaBox::GameObject* sun = new PizzaBox::GameObject();
	gameObjectList.push_back(sun);
	sun->AddComponent(new SolarSystem());
	sun->AddComponent(new PizzaBox::MeshRender("SphereModel", "SunTexture"));
	sun->AddComponent(new PizzaBox::Rigidbody(334672.021419f, false));							//334672.021419f   40.0f
	sun->GetTransform()->SetPosition(PizzaBox::Vector3(-10.0f, 0.0f, 0.0f));
	sun->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 20.0f, 0.0f));
	sun->GetTransform()->SetScale(PizzaBox::Vector3(8.0f, 8.0f, 8.0f));
	

	//Mercury
	PizzaBox::GameObject* mercury = new PizzaBox::GameObject();
	gameObjectList.push_back(mercury);
	sun->GetComponent<SolarSystem>()->planets.push_back(mercury);
	mercury->AddComponent(new PizzaBox::MeshRender("SphereModel", "MercuryTexture"));
	mercury->AddComponent(new PizzaBox::Rigidbody(0.0553f, false));
	mercury->GetTransform()->SetPosition(PizzaBox::Vector3(15.0f, -5.0f, 0.0f));
	mercury->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 5.2f, 0.0f));
	mercury->GetTransform()->SetScale(PizzaBox::Vector3(0.6f, 0.6f, 0.6f));
	mercury->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));
	
	//Venus
	PizzaBox::GameObject* venus = new PizzaBox::GameObject();
	gameObjectList.push_back(venus);
	sun->GetComponent<SolarSystem>()->planets.push_back(venus);
	venus->AddComponent(new PizzaBox::MeshRender("SphereModel", "VenusTexture"));
	venus->AddComponent(new PizzaBox::Rigidbody(0.815f, false));
	venus->GetTransform()->SetPosition(PizzaBox::Vector3(15.0f, 0.0f, 0.0f));
	venus->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 5.0f, 0.0f));
	venus->GetTransform()->SetScale(PizzaBox::Vector3(1.0f, 1.0f, 1.0f));
	venus->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));

	//Earth
	PizzaBox::GameObject* earth = new PizzaBox::GameObject();
	gameObjectList.push_back(earth);
	sun->GetComponent<SolarSystem>()->planets.push_back(earth);
	earth->AddComponent(new SolarSystem());
	earth->AddComponent(new PizzaBox::MeshRender("SphereModel", "EarthTexture"));
	earth->AddComponent(new PizzaBox::Rigidbody(1, false));
	earth->GetTransform()->SetPosition(PizzaBox::Vector3(20.0f, -10.0f, 0.0f));
	earth->GetTransform()->SetRotation(PizzaBox::Euler(-90.0f, 0.0f, 0.0f));
	earth->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 50.0f));
	earth->GetTransform()->SetScale(PizzaBox::Vector3(1.2f, 1.2f, 1.2f));
	earth->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));
	
		PizzaBox::GameObject* moon = new PizzaBox::GameObject();
		gameObjectList.push_back(moon);
		earth->GetComponent<SolarSystem>()->planets.push_back(moon);
		sun->GetComponent<SolarSystem>()->planets.push_back(moon);
		moon->AddComponent(new PizzaBox::MeshRender("SphereModel"));
		moon->AddComponent(new PizzaBox::Rigidbody(0.012f, false));
		moon->GetTransform()->SetPosition(earth->GetTransform()->GetPosition().x +  4.5f, earth->GetTransform()->GetPosition().y, 0.0f);
		moon->GetTransform()->SetScale(0.35f, 0.35f, 0.35f);
		moon->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 40.0f));
		moon->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));
		

	//Mars
	PizzaBox::GameObject* mars = new PizzaBox::GameObject();
	gameObjectList.push_back(mars);
	sun->GetComponent<SolarSystem>()->planets.push_back(mars);
	//mars->AddComponent(new SolarSystem());
	mars->AddComponent(new PizzaBox::MeshRender("SphereModel", "MarsTexture"));
	mars->AddComponent(new PizzaBox::Rigidbody(0.11f, false));
	mars->GetTransform()->SetPosition(PizzaBox::Vector3(25.0f, 0.0f, 0.0f));
	mars->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 46.0f, 0.0f));
	mars->GetTransform()->SetScale(PizzaBox::Vector3(0.8f, 0.8f, 0.8f));
	mars->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));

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
	sun->GetComponent<SolarSystem>()->planets.push_back(jupiter);
	//jupiter->AddComponent(new SolarSystem());
	jupiter->AddComponent(new PizzaBox::MeshRender("SphereModel", "JupiterTexture"));
	jupiter->AddComponent(new PizzaBox::Rigidbody(317.8f, false));
	jupiter->GetTransform()->SetPosition(PizzaBox::Vector3(32.0f, 0.0f, 0.0f));
	jupiter->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 100.0f, 0.0f));
	jupiter->GetTransform()->SetScale(PizzaBox::Vector3(3.5f, 3.5f, 3.5f));
	jupiter->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));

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
	sun->GetComponent<SolarSystem>()->planets.push_back(saturn);
	//saturn->AddComponent(new SolarSystem());
	saturn->AddComponent(new PizzaBox::MeshRender("SphereModel", "SaturnTexture"));
	saturn->AddComponent(new PizzaBox::Rigidbody(95.2f, false));
	saturn->GetTransform()->SetPosition(PizzaBox::Vector3(42.0f, 0.0f, 0.0f));
	saturn->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 70.0f, 0.0f));
	saturn->GetTransform()->SetScale(PizzaBox::Vector3(3.2f, 3.2f, 3.2f));
	saturn->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));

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
	sun->GetComponent<SolarSystem>()->planets.push_back(uranus);
	//uranus->AddComponent(new SolarSystem());
	uranus->AddComponent(new PizzaBox::MeshRender("SphereModel", "UranusTexture"));
	uranus->AddComponent(new PizzaBox::Rigidbody(14.6, false));
	uranus->GetTransform()->SetPosition(PizzaBox::Vector3(50.0f, 0.0f, 0.0f));
	uranus->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 60.0f, 0.0f));
	uranus->GetTransform()->SetScale(PizzaBox::Vector3(3.0f, 3.0f, 3.0f));
	uranus->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));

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
	sun->GetComponent<SolarSystem>()->planets.push_back(neptune);
	//neptune->AddComponent(new SolarSystem());
	neptune->AddComponent(new PizzaBox::MeshRender("SphereModel", "NeptuneTexture"));
	neptune->AddComponent(new PizzaBox::Rigidbody(17.2f, false));
	neptune->GetTransform()->SetPosition(PizzaBox::Vector3(58.0f, 0.0f, 0.0f));
	neptune->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 65.0f, 0.0f));
	neptune->GetTransform()->SetScale(PizzaBox::Vector3(3.0f, 3.0f, 3.0f));
	neptune->GetComponent<PizzaBox::Rigidbody>()->SetLinearVelocity(PizzaBox::Vector3(-0.2f, 47.3625f, 0.0f));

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


void SolarScene::Destroy() {
	for (PizzaBox::GameObject* go : gameObjectList) {
		go->Destroy();
		delete go;
		go = nullptr;
	}

	gameObjectList.clear();
	gameObjectList.shrink_to_fit();
}