#include "Game.h"
#include "Scenes/DefaultScene.h"
#include "Scenes/SolarScene.h"

#include <Core/SceneManager.h>
#include <Input/InputManager.h>

using namespace GamePackage;

Game::Game(const std::string name_) : GameInterface(name_){
}

Game::~Game(){
}

bool Game::Initialize(){      

	//Add scenes to the SceneManager
	PizzaBox::SceneManager::AddScene(new DefaultScene());
	//PizzaBox::SceneManager::AddScene(new SolarScene());

	return true;
}

void Game::Destroy(){
}