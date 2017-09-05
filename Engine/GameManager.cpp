#include "GameManager.h"

using namespace Vault;

GameManager::GameManager() : window(nullptr), inputManager(nullptr), gameInterface(nullptr), isRunning(false){
}

GameManager::~GameManager(){
}

bool GameManager::Initialize(GameInterface* gameInterface_){
	if(gameInterface_ == nullptr){
		return false;
	}else{
		gameInterface = gameInterface_;
	}

	window = new Window("Vault Engine", 800, 600);
	if(window->Initialize() == false){
		return false;
	}

	inputManager = new InputManager();
	if(inputManager->Initialize() == false){
		return false;
	}

	if(gameInterface->Initialize() == false){
		return false;
	}

	isRunning = true;
	return true;
}

void GameManager::Destroy(){
	window->Destroy();
	delete window;
	window = nullptr;
}

void GameManager::Run(){
	while(isRunning){
		if(inputManager->PollInput() == false){
			break;
		}

		window->UpdateWindow();
	}
}