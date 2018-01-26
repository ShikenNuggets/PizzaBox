#include "InputManager.h"
#include <SDL.h>
#include "GameManager.h"

using namespace Vault;

//Initialize static variables
std::vector<SDL_Keycode> InputManager::keysDown = std::vector<SDL_Keycode>();
std::vector<SDL_Keycode> InputManager::keysUp = std::vector<SDL_Keycode>();
std::vector<SDL_Keycode> InputManager::keysHeld = std::vector<SDL_Keycode>();

std::vector<Uint8> InputManager::mouseButtonsDown = std::vector<Uint8>();
std::vector<Uint8> InputManager::mouseButtonsUp = std::vector<Uint8>();
std::vector<Uint8> InputManager::mouseButtonsHeld = std::vector<Uint8>();

ScreenCoordinate InputManager::mousePosition = ScreenCoordinate(0, 0);

bool InputManager::Initialize(){
	keysDown.clear();
	keysDown.shrink_to_fit();
	keysUp.clear();
	keysUp.shrink_to_fit();
	keysHeld.clear();
	keysHeld.shrink_to_fit();
	mouseButtonsDown.clear();
	mouseButtonsDown.shrink_to_fit();
	mouseButtonsUp.clear();
	mouseButtonsUp.shrink_to_fit();
	mouseButtonsHeld.clear();
	mouseButtonsHeld.shrink_to_fit();
	return true;
}

void InputManager::Destroy(){
	keysDown.clear();
	keysDown.shrink_to_fit();
	keysUp.clear();
	keysUp.shrink_to_fit();
	keysHeld.clear();
	keysHeld.shrink_to_fit();
	mouseButtonsDown.clear();
	mouseButtonsDown.shrink_to_fit();
	mouseButtonsUp.clear();
	mouseButtonsUp.shrink_to_fit();
	mouseButtonsHeld.clear();
	mouseButtonsHeld.shrink_to_fit();
}

//Check all input events
void InputManager::PollInput(){
	//Buttons down and up should only be active for one frame
	//So we reset them every time we call this function
	keysDown.clear();
	keysUp.clear();
	mouseButtonsDown.clear();
	mouseButtonsUp.clear();

	SDL_Event event;
	while(SDL_PollEvent(&event)){
		switch (event.type) {
			case SDL_QUIT:
				GameManager::Stop(); //If a Quit event is triggered, end the game
				break;
			case SDL_KEYDOWN:
				AddKeyDown(event.key.keysym.sym);
				AddKeyHeld(event.key.keysym.sym);
				break;
			case SDL_KEYUP:
				AddKeyUp(event.key.keysym.sym);
				RemoveKeyHeld(event.key.keysym.sym);
				break;
			case SDL_MOUSEBUTTONDOWN:
				AddMouseButtonDown(event.button.button);
				AddMouseButtonHeld(event.button.button);;
				break;
			case SDL_MOUSEBUTTONUP:
				AddMouseButtonUp(event.button.button);
				RemoveMouseButtonHeld(event.button.button);
				break;
			case SDL_WINDOWEVENT:
				if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
					RenderEngine::OnResize(event.window.data1, event.window.data2);
				}
				break;
			default:
				break;
		}
	}

	int mouseX, mouseY;
	SDL_GetMouseState(&mouseX, &mouseY); //Gives us the X and Y position of the mouse
	mousePosition = ScreenCoordinate(static_cast<unsigned int>(mouseX), static_cast<unsigned int>(mouseY));
}

bool InputManager::GetKeyDown(SDL_Keycode key_){
	//If the inputted key is in the list of keysDown, then that key is down
	for(unsigned int i = 0; i < keysDown.size(); i++){
		if(keysDown[i] == key_){
			return true;
		}
	}

	return false;
}

bool InputManager::GetKeyUp(SDL_Keycode key_){
	//If the inputted key is in the list of keysUp, then that key is up
	for(unsigned int i = 0; i < keysUp.size(); i++){
		if(keysUp[i] == key_){
			return true;
		}
	}

	return false;
}

bool InputManager::GetKeyHeld(SDL_Keycode key_){
	//If the inputted key is in the list of keysHeld, then that key is being held
	for(unsigned int i = 0; i < keysHeld.size(); i++){
		if(keysHeld[i] == key_){
			return true;
		}
	}

	return false;
}

bool InputManager::GetMouseDown(Uint8 button){
	//If the inputted button is in the list of buttons down, then that button is down
	for(unsigned int i = 0; i < mouseButtonsDown.size(); i++){
		if(mouseButtonsDown[i] == button){
			return true;
		}
	}

	return false;
}

bool InputManager::GetMouseUp(Uint8 button){
	//If the inputted button is in the list of buttons up, then that button is up
	for(unsigned int i = 0; i < mouseButtonsUp.size(); i++){
		if(mouseButtonsUp[i] == button){
			return true;
		}
	}

	return false;
}

bool InputManager::GetMouseHeld(Uint8 button){
	//If the inputted button is in the list of buttons held, then that button is being held
	for(unsigned int i = 0; i < mouseButtonsHeld.size(); i++){
		if(mouseButtonsHeld[i] == button){
			return true;
		}
	}

	return false;
}

ScreenCoordinate InputManager::GetMousePosition(){
	//Returns the mouse position we calculated for this frame
	return mousePosition;
}

void InputManager::AddKeyDown(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysDown.size(); i++){
		if(keysDown[i] == key_){
			//If the key is already in the list then there's no need to add it again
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
	std::string key = SDL_GetKeyName(key_);
	Debug::LogWarning("Attempted to remove '" + key + "' key from keysDown list!");
}

void InputManager::RemoveKeyUp(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysUp.size(); i++){
		if(keysUp[i] == key_){
			keysUp.erase(keysUp.begin() + i);
			return;
		}
	}
	std::string key = SDL_GetKeyName(key_);
	Debug::LogWarning("Attempted to remove '" + key + "' key from keysUp list!");
}

void InputManager::RemoveKeyHeld(SDL_Keycode key_){
	for(unsigned int i = 0; i < keysHeld.size(); i++){
		if(keysHeld[i] == key_){
			keysHeld.erase(keysHeld.begin() + i);
			return;
		}
	}
	std::string key = SDL_GetKeyName(key_);
	Debug::LogWarning("Attempted to remove '" + key + "' key from keysHeld list!");
}

void InputManager::AddMouseButtonDown(Uint8 button){
	Debug::LogWarning("Attempted to add mouse button '" + std::to_string(button) + "' to mouseButtonsDown list!");

	for(unsigned int i = 0; i < mouseButtonsDown.size(); i++){
		if(mouseButtonsDown[i] == button){
			Debug::LogWarning("Attempted to add mouse button '" + std::to_string(button) + "' to mouseButtonsDown list!");
			return;
		}
	}

	mouseButtonsDown.push_back(button);
}

void InputManager::AddMouseButtonUp(Uint8 button){
	for(unsigned int i = 0; i < mouseButtonsUp.size(); i++){
		if(mouseButtonsUp[i] == button){
			Debug::LogWarning("Attempted to add mouse button '" + std::to_string(button) + "' to mouseButtonsUp list!");
			return;
		}
	}

	mouseButtonsUp.push_back(button);
}

void InputManager::AddMouseButtonHeld(Uint8 button){
	for(unsigned int i = 0; i < mouseButtonsHeld.size(); i++){
		if(mouseButtonsHeld[i] == button){
			Debug::LogWarning("Attempted to add mouse button '" + std::to_string(button) + "' to mouseButtonsHeld list!");
			return;
		}
	}

	mouseButtonsHeld.push_back(button);
}

void InputManager::RemoveMouseButtonDown(Uint8 button){
	for(unsigned int i = 0; i < mouseButtonsDown.size(); i++){
		if(mouseButtonsDown[i] == button){
			mouseButtonsDown.erase(mouseButtonsDown.begin() + i);
			return;
		}
	}
	Debug::LogWarning("Attempted to remove mouse button '" + std::to_string(button) + "' from mouseButtonsDown list!");
}

void InputManager::RemoveMouseButtonUp(Uint8 button){
	for(unsigned int i = 0; i < mouseButtonsUp.size(); i++){
		if(mouseButtonsUp[i] == button){
			mouseButtonsUp.erase(mouseButtonsUp.begin() + i);
			return;
		}
	}
	Debug::LogWarning("Attempted to remove mouse button '" + std::to_string(button) + "' from mouseButtonsUp list!");
}

void InputManager::RemoveMouseButtonHeld(Uint8 button){
	for(unsigned int i = 0; i < mouseButtonsHeld.size(); i++){
		if(mouseButtonsHeld[i] == button){
			mouseButtonsHeld.erase(mouseButtonsHeld.begin() + i);
			return;
		}
	}
	Debug::LogWarning("Attempted to remove mouse button '" + std::to_string(button) + "' from mouseButtonsHeld list!");
}