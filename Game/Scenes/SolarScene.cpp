#include "SolarScene.h"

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
	sun->AddComponent(new PizzaBox::Rigidbody(50.0f, false));							//334672.021419f
	sun->GetTransform()->SetPosition(PizzaBox::Vector3(-10.0f, 0.0f, 0.0f));
	sun->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 20.0f, 0.0f));
	sun->GetTransform()->SetScale(PizzaBox::Vector3(7.0f, 7.0f, 7.0f));


	//Mercury
	PizzaBox::GameObject* mercury = new PizzaBox::GameObject();
	gameObjectList.push_back(mercury);
	sun->GetComponent<SolarSystem>()->planets.push_back(mercury);
	mercury->AddComponent(new PizzaBox::MeshRender("SphereModel", "MercuryTexture"));
	mercury->AddComponent(new PizzaBox::Rigidbody(0.0553f, false));
	mercury->GetTransform()->SetPosition(PizzaBox::Vector3(5.0f, 0.0f, 0.0f));
	mercury->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 5.2f, 0.0f));
	mercury->GetTransform()->SetScale(PizzaBox::Vector3(1.0f, 1.0f, 1.0f));
	mercury->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

	//Venus
	PizzaBox::GameObject* venus = new PizzaBox::GameObject();
	gameObjectList.push_back(venus);
	sun->GetComponent<SolarSystem>()->planets.push_back(venus);
	venus->AddComponent(new PizzaBox::MeshRender("SphereModel", "VenusTexture"));
	venus->AddComponent(new PizzaBox::Rigidbody(0.815f, false));
	venus->GetTransform()->SetPosition(PizzaBox::Vector3(5.0f, 0.0f, 0.0f));
	venus->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 5.0f, 0.0f));
	venus->GetTransform()->SetScale(PizzaBox::Vector3(1.0f, 1.0f, 1.0f));
	venus->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

	//Earth
	PizzaBox::GameObject* earth = new PizzaBox::GameObject();
	gameObjectList.push_back(earth);
	sun->GetComponent<SolarSystem>()->planets.push_back(earth);
	earth->AddComponent(new PizzaBox::MeshRender("SphereModel", "EarthTexture"));
	earth->AddComponent(new PizzaBox::Rigidbody(1, false));
	earth->GetTransform()->SetPosition(PizzaBox::Vector3(10.0f, 0.0f, 0.0f));
	earth->GetTransform()->SetRotation(PizzaBox::Euler(-90.0f, 0.0f, 0.0f));
	earth->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 0.0f, 50.0f));
	earth->GetTransform()->SetScale(PizzaBox::Vector3(1.0f, 1.0f, 1.0f));
	earth->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

	//Mars
	PizzaBox::GameObject* mars = new PizzaBox::GameObject();
	gameObjectList.push_back(mars);
	sun->GetComponent<SolarSystem>()->planets.push_back(mars);
	mars->AddComponent(new PizzaBox::MeshRender("SphereModel", "MarsTexture"));
	mars->AddComponent(new PizzaBox::Rigidbody(0.11f, false));
	mars->GetTransform()->SetPosition(PizzaBox::Vector3(15.0f, 0.0f, 0.0f));
	mars->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 46.0f, 0.0f));
	mars->GetTransform()->SetScale(PizzaBox::Vector3(1.0f, 1.0f, 1.0f));
	mars->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

	//Jupiter
	PizzaBox::GameObject* jupiter = new PizzaBox::GameObject();
	gameObjectList.push_back(jupiter);
	sun->GetComponent<SolarSystem>()->planets.push_back(jupiter);
	jupiter->AddComponent(new PizzaBox::MeshRender("SphereModel", "JupiterTexture"));
	jupiter->AddComponent(new PizzaBox::Rigidbody(317.8f, false));
	jupiter->GetTransform()->SetPosition(PizzaBox::Vector3(22.0f, 0.0f, 0.0f));
	jupiter->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 100.0f, 0.0f));
	jupiter->GetTransform()->SetScale(PizzaBox::Vector3(3.5f, 3.5f, 3.5f));
	jupiter->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

	//Saturn
	PizzaBox::GameObject* saturn = new PizzaBox::GameObject();
	gameObjectList.push_back(saturn);
	sun->GetComponent<SolarSystem>()->planets.push_back(saturn);
	saturn->AddComponent(new PizzaBox::MeshRender("SphereModel", "SaturnTexture"));
	saturn->AddComponent(new PizzaBox::Rigidbody(95.2f, false));
	saturn->GetTransform()->SetPosition(PizzaBox::Vector3(32.0f, 0.0f, 0.0f));
	saturn->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 70.0f, 0.0f));
	saturn->GetTransform()->SetScale(PizzaBox::Vector3(3.5f, 3.5f, 3.5f));
	saturn->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

	//Uranus
	PizzaBox::GameObject* uranus = new PizzaBox::GameObject();
	gameObjectList.push_back(uranus);
	sun->GetComponent<SolarSystem>()->planets.push_back(uranus);
	uranus->AddComponent(new PizzaBox::MeshRender("SphereModel", "UranusTexture"));
	uranus->AddComponent(new PizzaBox::Rigidbody(14.6, false));
	uranus->GetTransform()->SetPosition(PizzaBox::Vector3(42.0f, 0.0f, 0.0f));
	uranus->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 60.0f, 0.0f));
	uranus->GetTransform()->SetScale(PizzaBox::Vector3(3.0f, 3.0f, 3.0f));
	uranus->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));

	//Neptune
	PizzaBox::GameObject* neptune = new PizzaBox::GameObject();
	gameObjectList.push_back(neptune);
	sun->GetComponent<SolarSystem>()->planets.push_back(neptune);
	neptune->AddComponent(new PizzaBox::MeshRender("SphereModel", "NeptuneTexture"));
	neptune->AddComponent(new PizzaBox::Rigidbody(17.2f, false));
	neptune->GetTransform()->SetPosition(PizzaBox::Vector3(53.0f, 0.0f, 0.0f));
	neptune->GetComponent<PizzaBox::Rigidbody>()->AngularImpulse(PizzaBox::Vector3(0.0f, 65.0f, 0.0f));
	neptune->GetTransform()->SetScale(PizzaBox::Vector3(2.5f, 2.5f, 2.5f));
	neptune->GetComponent<PizzaBox::Rigidbody>()->Impulse(PizzaBox::Vector3(0.0f, 1.0f, 0.0f));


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