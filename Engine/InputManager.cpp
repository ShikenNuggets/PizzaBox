#include "InputManager.h"

using namespace Vault;

InputManager::InputManager(){
}

InputManager::~InputManager(){
}

bool InputManager::Initialize(){
	return true;
}

void InputManager::Destroy(){
}

bool InputManager::PollInput(){
	SDL_Event event;

	while(SDL_PollEvent(&event)){
		if(event.type == SDL_QUIT){
			return false;
		}else if(event.type == SDL_KEYDOWN){
			//AddKeyDown(event.key.keysym.sym);
			//AddKeyHeld(event.key.keysym.sym);
		}else if(event.type == SDL_KEYUP){
			//AddKeyUp(event.key.keysym.sym);
			//RemoveKeyHeld(event.key.keysym.sym);
		}
	}

	return true;
}