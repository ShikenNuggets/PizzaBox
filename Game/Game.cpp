#include "Game.h"
#include "DefaultScene.h"

#include "../Engine/Core/SceneManager.h"

using namespace GamePackage;

Game::Game(std::string name_) : GameInterface(name_){
}

Game::~Game(){}

bool Game::Initialize(){
	//Things that will happen here
		//Load configuration files
		//Add resources to the ResourceManager
		//Add buttons/axes/whatever to the InputManager
		//Add scenes to the SceneManager

	Vault::SceneManager::AddScene(new DefaultScene());

	//We do this in the GameManager now
	//Vault::SceneManager::LoadInitialScene() == false);

	return true;
}

void Game::Destroy(){
}