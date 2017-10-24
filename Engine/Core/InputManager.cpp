#include "InputManager.h"

#include <iostream>

#include "GameManager.h"

using namespace Vault;

bool InputManager::Initialize(){
	return true;
}

void InputManager::Destroy(){
	//Nothing to destroy at the moment
}

//Check all input events
//If a Quit Event occurs, return false to tell the Engine to end the game
void InputManager::PollInput(){
	SDL_Event event;

	while(SDL_PollEvent(&event)){
		if(event.type == SDL_QUIT){
			GameManager::Stop(); //If a Quit event is triggered, end the game
			return; //No point in checking any other input in this case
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