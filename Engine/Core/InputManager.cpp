#include "InputManager.h"
#include <SDL.h>
#include "GameManager.h"

using namespace Vault;

//Initialize static variables
std::set<SDL_Keycode> InputManager::keysDown = std::set<SDL_Keycode>();
std::set<SDL_Keycode> InputManager::keysUp = std::set<SDL_Keycode>();
std::set<SDL_Keycode> InputManager::keysHeld = std::set<SDL_Keycode>();

std::set<Uint8> InputManager::mouseButtonsDown = std::set<Uint8>();
std::set<Uint8> InputManager::mouseButtonsUp = std::set<Uint8>();
std::set<Uint8> InputManager::mouseButtonsHeld = std::set<Uint8>();

ScreenCoordinate InputManager::mousePosition = ScreenCoordinate(0, 0);

std::vector<SDL_Joystick*> InputManager::gamepads = std::vector<SDL_Joystick*>();

//The way SDL handles analog sticks on a game controller is that it converts its position
//into a number between -32768 to 32767. This mean a light tap could report a position of 1000+
//We want to ignore light taps, so we need a dead zone where input from the joystick is ignored
const int InputManager::gamepadDeadZone = 8000;

bool InputManager::Initialize(){
	keysDown.clear();
	keysUp.clear();
	keysHeld.clear();
	mouseButtonsDown.clear();
	mouseButtonsUp.clear();
	mouseButtonsHeld.clear();

	for(int i = 0; i < SDL_NumJoysticks(); i++){
		SDL_Joystick* joystick = SDL_JoystickOpen(i);
		if(joystick == nullptr){
			Debug::LogError("Unable to open GameController! SDL Error: " + std::string(SDL_GetError()));
			return false;
		}
		gamepads.push_back(joystick);
	}
	gamepads.shrink_to_fit();

	return true;
}

void InputManager::Destroy(){
	for(SDL_Joystick* js : gamepads){
		SDL_JoystickClose(js);
		js = nullptr;
	}
	gamepads.clear();

	keysDown.clear();
	keysUp.clear();
	keysHeld.clear();
	mouseButtonsDown.clear();
	mouseButtonsUp.clear();
	mouseButtonsHeld.clear();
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
		switch(event.type){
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
				if(event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED){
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
	return keysDown.find(key_) != keysDown.end();
}

bool InputManager::GetKeyUp(SDL_Keycode key_){
	//If the inputted key is in the list of keysUp, then that key is up
	return keysUp.find(key_) != keysUp.end();
}

bool InputManager::GetKeyHeld(SDL_Keycode key_){
	//If the inputted key is in the list of keysHeld, then that key is being held
	return keysHeld.find(key_) != keysHeld.end();
}

bool InputManager::GetMouseDown(Uint8 button){
	//If the inputted button is in the list of buttons down, then that button is down
	return mouseButtonsDown.find(button) != mouseButtonsDown.end();
}

bool InputManager::GetMouseUp(Uint8 button){
	//If the inputted button is in the list of buttons up, then that button is up
	return mouseButtonsUp.find(button) != mouseButtonsUp.end();
}

bool InputManager::GetMouseHeld(Uint8 button){
	//If the inputted button is in the list of buttons held, then that button is being held
	return mouseButtonsHeld.find(button) != mouseButtonsHeld.end();
}

ScreenCoordinate InputManager::GetMousePosition(){
	//Returns the mouse position we calculated for this frame
	return mousePosition;
}

short InputManager::GetGamepadAxis(const unsigned int gamepad_, const int axis_){
	if(gamepad_ < gamepads.size()){
		int numberOfAxes = SDL_JoystickNumAxes(gamepads[gamepad_]);
		if(numberOfAxes < 0){
			Debug::LogError("Could not get the number of axes for this joystick! SDL Error: " + std::string(SDL_GetError()));
			return 0;
		}

		if(axis_ < numberOfAxes){
			short axisValue = SDL_JoystickGetAxis(gamepads[gamepad_], axis_);
			if(axisValue == 0 && !std::string(SDL_GetError()).empty()){
				Debug::LogError("Could not get axis value! SDL Error: " + std::string(SDL_GetError()));
			}

			if(axisValue > gamepadDeadZone || axisValue < -gamepadDeadZone){
				return axisValue;
			}
		}
	}

	return 0;
}

void InputManager::AddKeyDown(SDL_Keycode key_){
	keysDown.insert(key_);
}

void InputManager::AddKeyUp(SDL_Keycode key_){
	keysUp.insert(key_);
}

void InputManager::AddKeyHeld(SDL_Keycode key_){
	keysHeld.insert(key_);
}

void InputManager::RemoveKeyDown(SDL_Keycode key_){
	#ifdef _DEBUG
		if(keysDown.find(key_) == keysDown.end()){
			std::string key = SDL_GetKeyName(key_);
			Debug::LogWarning("Attempted to remove '" + key + "' key from keysDown list!");
			return;
		}
	#endif //_DEBUG

	keysDown.erase(key_);
}

void InputManager::RemoveKeyUp(SDL_Keycode key_){
	#ifdef _DEBUG
		if(keysUp.find(key_) == keysUp.end()){
			std::string key = SDL_GetKeyName(key_);
			Debug::LogWarning("Attempted to remove '" + key + "' key from keysUp list!");
			return;
		}
	#endif //_DEBUG

	keysUp.erase(key_);
}

void InputManager::RemoveKeyHeld(SDL_Keycode key_){
	#ifdef _DEBUG
		if(keysHeld.find(key_) == keysHeld.end()){
			std::string key = SDL_GetKeyName(key_);
			Debug::LogWarning("Attempted to remove '" + key + "' key from keysUp list!");
			return;
		}
	#endif //_DEBUG

	keysHeld.erase(key_);
}

void InputManager::AddMouseButtonDown(Uint8 button){
	#ifdef _DEBUG
		if(mouseButtonsDown.find(button) != mouseButtonsDown.end()){
			Debug::LogWarning("Attempted to re-add mouse button '" + std::to_string(button) + "' to mouseButtonsDown list!");
			return;
		}
	#endif //_DEBUG

	mouseButtonsDown.insert(button);
}

void InputManager::AddMouseButtonUp(Uint8 button){
	#ifdef _DEBUG
		if(mouseButtonsUp.find(button) != mouseButtonsUp.end()){
			Debug::LogWarning("Attempted to re-add mouse button '" + std::to_string(button) + "' to mouseButtonsUp list!");
			return;
		}
	#endif //_DEBUG

	mouseButtonsUp.insert(button);
}

void InputManager::AddMouseButtonHeld(Uint8 button){
	#ifdef _DEBUG
		if(mouseButtonsHeld.find(button) != mouseButtonsHeld.end()){
			Debug::LogWarning("Attempted to re-add mouse button '" + std::to_string(button) + "' to mouseButtonsHeld list!");
			return;
		}
	#endif //_DEBUG

	mouseButtonsHeld.insert(button);
}

void InputManager::RemoveMouseButtonDown(Uint8 button){
	#ifdef _DEBUG
		if(mouseButtonsDown.find(button) == mouseButtonsDown.end()){
			Debug::LogWarning("Attempted to remove mouse button '" + std::to_string(button) + "' from mouseButtonsDown list!");
			return;
		}
	#endif //_DEBUG

	mouseButtonsDown.erase(button);	
}

void InputManager::RemoveMouseButtonUp(Uint8 button){
	#ifdef _DEBUG
		if(mouseButtonsUp.find(button) == mouseButtonsUp.end()){
			Debug::LogWarning("Attempted to remove mouse button '" + std::to_string(button) + "' from mouseButtonsUp list!");
			return;
		}
	#endif // _DEBUG

	mouseButtonsUp.erase(button);
}

void InputManager::RemoveMouseButtonHeld(Uint8 button){
	#ifdef _DEBUG
		if(mouseButtonsHeld.find(button) == mouseButtonsHeld.end()){
			Debug::LogWarning("Attempted to remove mouse button '" + std::to_string(button) + "' from mouseButtonsHeld list!");
			return;
		}
	#endif //_DEBUG

	mouseButtonsHeld.erase(button);
}