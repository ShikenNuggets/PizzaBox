#include "InputManager.h"

#include <iostream>

#include "GameManager.h"

using namespace Vault;

InputManager* InputManager::instance = nullptr;

bool InputManager::Initialize(){
	if(instance != nullptr){
		std::cout << "Warning: InputManager has already been initialized! Ending function prematurely to avoid memory leak." << std::endl;
		return true;
	}

	instance = new InputManager();
	return true;
}

void InputManager::Destroy(){
	if(instance != nullptr){
		delete instance;
		instance = nullptr;
	}
}

//Check all input events
//If a Quit Event occurs, return false to tell the Engine to end the game
void InputManager::PollInput(){
	SDL_Event event;

	while(SDL_PollEvent(&event)){
		if(event.type == SDL_QUIT){
			GameManager::Stop(); //If a Quit event is triggered, end the game
		}else if(event.type == SDL_KEYDOWN){
			//This is just some old stuff I want to implement eventually
			//AddKeyDown(event.key.keysym.sym);
			//AddKeyHeld(event.key.keysym.sym);
		}else if(event.type == SDL_KEYUP){
			//AddKeyUp(event.key.keysym.sym);
			//RemoveKeyHeld(event.key.keysym.sym);
		}
	}
}

//Initialize any variables to default values
InputManager::InputManager(){
}

//This class has no pointer member variables so this doesn't need to do anything
InputManager::~InputManager(){
}