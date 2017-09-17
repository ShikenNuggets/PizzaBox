#include "Game.h"

using namespace SpaceGame;

Game::Game(std::string name_) : GameInterface(name_){
}

Game::~Game(){
}

bool Game::Initialize(){
	return true;
}
void Game::Input() {
}
void Game::Update() {
}
void Game::Render() {
}

void Game::Destroy(){
}