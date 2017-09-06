#include "GameManager.h"

#include <iostream>

using namespace Vault;

GameManager::GameManager() : window(nullptr), inputManager(nullptr), gameInterface(nullptr), isRunning(false){
}

GameManager::~GameManager(){
}

bool GameManager::Initialize(GameInterface* gameInterface_){
	if(gameInterface_ == nullptr){
		std::cout << "Error: No GameInterface found!" << std::endl;
		return false;
	}else{
		gameInterface = gameInterface_;
	}

	window = new Window("Vault Engine", 800, 600);
	if(window->Initialize() == false){
		std::cout << "Error: Window could not be initialized!" << std::endl;
		return false;
	}

	inputManager = new InputManager();
	if(inputManager->Initialize() == false){
		std::cout << "Error: InputManager could not be initialized!" << std::endl;
		return false;
	}

	if(gameInterface->Initialize() == false){
		std::cout << "Error: GameInterface could not be initialized!" << std::endl;
		return false;
	}

	isRunning = true;
	return true;
}

void GameManager::Destroy(){
	gameInterface->Destroy();

	inputManager->Destroy();
	delete inputManager;
	inputManager = nullptr;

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