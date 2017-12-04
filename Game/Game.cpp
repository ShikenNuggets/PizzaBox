#include "Game.h"
#include "DefaultScene.h"

#include "../Engine/Resource/ResourceManager.h"
#include "../Engine/Core/SceneManager.h"
#include "../Engine/Graphics/Model.h"

using namespace GamePackage;

Game::Game(std::string name_) : GameInterface(name_){
}

Game::~Game(){}

bool Game::Initialize(){
	//Add resources to the ResourceManager
	Vault::ResourceManager::AddResource("SkullModel", new Vault::Model("Resources/Models/skull.obj"));
	Vault::ResourceManager::AddResource("CubeModel", new Vault::Model("Resources/Models/cube.obj"));
	Vault::ResourceManager::AddResource("SphereModel", new Vault::Model("Resources/Models/sphere.obj"));

	//Add scenes to the SceneManager
	Vault::SceneManager::AddScene(new DefaultScene());

	//We do this in the GameManager now
	//Vault::SceneManager::LoadInitialScene() == false);

	//Other things that will happen here
	//Load configuration files	
	//Add buttons/axes/whatever to the InputManager

	return true;
}

void Game::Destroy(){
}