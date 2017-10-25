#include "InputManager.h"

#include <iostream>

#include "GameManager.h"

using namespace Vault;

//Initialize static variables
std::vector<SDL_Keycode> InputManager::keysDown = std::vector<SDL_Keycode>();
std::vector<SDL_Keycode> InputManager::keysUp = std::vector<SDL_Keycode>();
std::vector<SDL_Keycode> InputManager::keysHeld = std::vector<SDL_Keycode>();

bool InputManager::Initialize(){
	keysDown.clear();
	keysDown.shrink_to_fit();
	keysUp.clear();
	keysUp.shrink_to_fit();
	keysHeld.clear();
	keysHeld.shrink_to_fit();
	return true;
}

void InputManager::Destroy(){
	//Nothing to destroy at the moment
}

//Check all input events
//If a Quit Event occurs, return false to tell the Engine to end the game
void InputManager::PollInput(){
	SDL_Event event;

	keysDown.clear();
	keysUp.clear();

	while(SDL_PollEvent(&event)){
		if(event.type == SDL_QUIT){
			GameManager::Stop(); //If a Quit event is triggered, end the game
			return; //No point in checking any other input in this case
		}else if(event.type == SDL_KEYDOWN){
			AddKeyDown(event.key.keysym.sym);
			AddKeyHeld(event.key.keysym.sym);
		}else if(event.type == SDL_KEYUP){
			AddKeyUp(event.key.keysym.sym);
			RemoveKeyHeld(event.key.keysym.sym);
		}
	}
}

bool InputManager::GetKeyDown(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysDown.size(); i++){
		if(keysDown[i] == key_){
			return true;
		}
	}

	return false;
}

bool InputManager::GetKeyUp(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysUp.size(); i++){
		if(keysUp[i] == key_){
			return true;
		}
	}

	return false;
}

bool InputManager::GetKeyHeld(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysHeld.size(); i++){
		if(keysHeld[i] == key_){
			return true;
		}
	}

	return false;
}

void InputManager::AddKeyDown(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysDown.size(); i++){
		if(keysDown[i] == key_){
			return;
		}
	}

	keysDown.push_back(key_);
}

void InputManager::AddKeyUp(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysUp.size(); i++){
		if(keysUp[i] == key_){
			return;
		}
	}

	keysUp.push_back(key_);
}

void InputManager::AddKeyHeld(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysHeld.size(); i++){
		if(keysHeld[i] == key_){
			return;
		}
	}

	keysHeld.push_back(key_);
}

void InputManager::RemoveKeyDown(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysDown.size(); i++){
		if(keysDown[i] == key_){
			keysDown.erase(keysDown.begin() + i);
			return;
		}
	}
}

void InputManager::RemoveKeyUp(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysUp.size(); i++){
		if(keysUp[i] == key_){
			keysUp.erase(keysUp.begin() + i);
			return;
		}
	}
}

void InputManager::RemoveKeyHeld(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysHeld.size(); i++){
		if(keysHeld[i] == key_){
			keysHeld.erase(keysHeld.begin() + i);
			return;
		}
	}
}