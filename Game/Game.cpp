#include "Game.h"
#include "DefaultScene.h"

#include "../Engine/Core/SceneManager.h"


using namespace GamePackage;

Game::Game(std::string name_) : GameInterface(name_){}
Game::~Game(){}

bool Game::Initialize(){
	Vault::SceneManager::AddScene(new DefaultScene());	
	Vault::SceneManager::LoadScene(0);
	return true;
}
void Game::Input() {
}
void Game::Update(float deltaTime_) {
}
void Game::Render() {
}

void Game::Destroy(){
}