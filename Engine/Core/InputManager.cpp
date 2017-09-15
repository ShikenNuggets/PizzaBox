#include "InputManager.h"

using namespace Vault;

//Initialize any variables to default values
InputManager::InputManager(){
}

InputManager::~InputManager(){
}

bool InputManager::Initialize(){
	return true;
}

//Not sure if we really need this, I doubt we'll be destroying this without destroying the whole engine
void InputManager::Destroy(){
}

//Check all input events
//If a Quit Event occurs, return false to tell the Engine to end the game
bool InputManager::PollInput(){
	SDL_Event event;

	while(SDL_PollEvent(&event)){
		if(event.type == SDL_QUIT){
			return false;
		}else if(event.type == SDL_KEYDOWN){
			//This is just some old stuff I want to implement eventually
			//AddKeyDown(event.key.keysym.sym);
			//AddKeyHeld(event.key.keysym.sym);
		}else if(event.type == SDL_KEYUP){
			//AddKeyUp(event.key.keysym.sym);
			//RemoveKeyHeld(event.key.keysym.sym);
		}
	}

	return true;
}