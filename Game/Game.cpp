#include "Game.h"
#include "DefaultScene.h"

#include "../Engine/Core/SceneManager.h"

using namespace GamePackage;

Game::Game(std::string name_) : GameInterface(name_){
}

Game::~Game(){}

bool Game::Initialize(){
	Vault::SceneManager::AddScene(new DefaultScene());

	//We do this in the GameManager now
	//if(Vault::SceneManager::LoadInitialScene() == false){
	//	return false;
	//}

	return true;
}

void Game::Destroy(){
}