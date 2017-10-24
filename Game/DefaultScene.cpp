#include "DefaultScene.h"

#include "../Engine/Graphics/Camera.h"
#include "../Engine/Graphics/MeshRender.h"
#include "../Engine/Physic/Rigidbody.h"
#include "../Engine/Audio/AudioListener.h"
#include "../Engine/Audio/AudioSource.h"
#include "../Engine/Tools/Debug.h"

using namespace GamePackage;

DefaultScene::DefaultScene() : Scene(){
}

DefaultScene::~DefaultScene(){}

bool DefaultScene::Initialize(){
	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[0]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 20.0f));
	gameObjectList[0]->AddComponent(new Vault::Camera());
	gameObjectList[0]->AddComponent(new Vault::AudioListener());

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[1]->GetTransform()->SetPosition(Vault::Vector3(0.0f, 0.0f, 0.0f));
	gameObjectList[1]->AddComponent(new Vault::MeshRender("Resources/Models/chair.obj"));
	//Uncomment this for background music
	//Song files are fairly big so don't put them in the git repository
	//gameObjectList[1]->AddComponent(new Vault::AudioSource("Resources/Music/Motherlode.mp3", Vault::AudioSource::SoundType::AUDIOSOURCE_2D));
		//child Object
		gameObjectList[1]->AddChild(new Vault::GameObject());
		gameObjectList[1]->GetChild(0)->GetTransform()->SetPosition(Vault::Vector3(-5.0f, 2.0f, 0.0f));
		gameObjectList[1]->GetChild(0)->AddComponent(new Vault::MeshRender("Resources/Models/skull.obj"));
		
	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[2]->GetTransform()->SetPosition(Vault::Vector3(-5.0f, 2.0f, 0.0f));
	gameObjectList[2]->AddComponent(new Vault::MeshRender("Resources/Models/sphere.obj"));
	gameObjectList[2]->AddComponent(new Vault::Rigidbody(10));

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[3]->GetTransform()->SetPosition(Vault::Vector3(-8.0f, 8.0f, 0.0f));
	gameObjectList[3]->AddComponent(new Vault::MeshRender("Resources/Models/skull.obj"));
	gameObjectList[3]->AddComponent(new Vault::Rigidbody(10));

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[4]->GetTransform()->SetPosition(Vault::Vector3(3.0f, 0.0f, 0.0f));
	gameObjectList[4]->GetTransform()->SetRotation(270.0f, Vault::Vector3(0.0f, 0.0f, 1.0f));
	gameObjectList[4]->AddComponent(new Vault::MeshRender("Resources/Models/chair.obj"));

	gameObjectList.push_back(new Vault::GameObject());
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(0.0f, -9.0f, 0.0f);
	gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetScale(25.0f, 0.01f, 300.0f);
	gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender("Resources/Models/cube.obj"));

	//Change the 5 to whatever to have more objects
	for(int i = 0; i < 500; i++){
		Vault::Vector3 position = Vault::Vector3(12.0f - (i / 5.0f), 0.0f + (i / 2.0f), 15.0f - static_cast<float>(i * 5));

		gameObjectList.push_back(new Vault::GameObject());
		gameObjectList[gameObjectList.size() - 1]->GetTransform()->SetPosition(position);
		//You can change this to a skull if you want but it'll take forever to load
		gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::MeshRender("Resources/Models/cube.obj"));
		gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::Rigidbody(20));
		//Uncomment this for audio (beware of ear rape!!!)
		//gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::AudioSource("Resources/SFX/Hit.wav"));
		//Remove this comment to test the RemoveComponent function
		//gameObjectList[gameObjectList.size() - 1]->RemoveComponent<Vault::MeshRender>();
	}

	for(Vault::GameObject* go : gameObjectList){
		if(go->Initialize() == false){
			Vault::Debug::LogError("GameObject could not be initialized!");
			return false;
		}
	}

	for(Vault::GameObject* go : gameObjectList){
		Vault::AudioSource* as = go->GetComponent<Vault::AudioSource>();
		if(as != nullptr){
			as->PlayContinuous();
		}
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