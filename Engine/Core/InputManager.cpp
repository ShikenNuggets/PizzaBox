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
int InputManager::mouseWheelX = 0;
int InputManager::mouseWheelY = 0;

std::vector<Gamepad*> InputManager::gamepads = std::vector<Gamepad*>();

bool InputManager::Initialize(){
	keysDown.clear();
	keysUp.clear();
	keysHeld.clear();
	mouseButtonsDown.clear();
	mouseButtonsUp.clear();
	mouseButtonsHeld.clear();

	return true;
}

void InputManager::Destroy(){
	for(unsigned int i = 0; i < gamepads.size(); i++){
		RemoveGamepad(i);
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

	mouseWheelX = 0;
	mouseWheelY = 0;

	for(Gamepad* gp : gamepads){
		gp->buttonsDown.clear();
		gp->buttonsUp.clear();
	}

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
			case SDL_MOUSEMOTION:
				int mouseX, mouseY;
				SDL_GetMouseState(&mouseX, &mouseY); //Gives us the X and Y position of the mouse
				mousePosition = ScreenCoordinate(static_cast<unsigned int>(mouseX), static_cast<unsigned int>(mouseY));
				break;
			case SDL_MOUSEBUTTONDOWN:
				AddMouseButtonDown(event.button.button);
				AddMouseButtonHeld(event.button.button);;
				break;
			case SDL_MOUSEBUTTONUP:
				AddMouseButtonUp(event.button.button);
				RemoveMouseButtonHeld(event.button.button);
				break;
			case SDL_MOUSEWHEEL:
				mouseWheelX = event.wheel.x;
				mouseWheelY = event.wheel.y;
				break;
			case SDL_JOYDEVICEADDED:
				if(AddGamepad(event.jdevice.which) == false){
					Debug::DisplayFatalErrorMessage("Error!", "Gamepad could not be connected! SDL Error: " + std::string(SDL_GetError()));
					GameManager::Stop();
					break;
				}
				Debug::Log("Gamepad " + std::to_string(event.jdevice.which) + " connected successfully", __FILE__, __LINE__);
				break;
			case SDL_JOYDEVICEREMOVED:
				RemoveGamepad(event.jdevice.which);
				Debug::Log("Gamepad " + std::to_string(event.jdevice.which) + " disconnected successfully", __FILE__, __LINE__);
				break;
			case SDL_JOYBUTTONDOWN:
				gamepads[event.jbutton.which]->AddButtonDown(event.jbutton.button);
				gamepads[event.jbutton.which]->AddButtonHeld(event.jbutton.button);
				break;
			case SDL_JOYBUTTONUP:
				gamepads[event.jbutton.which]->AddButtonUp(event.jbutton.button);
				gamepads[event.jbutton.which]->RemoveButtonHeld(event.jbutton.button);
				break;
			case SDL_JOYAXISMOTION:
				gamepads[event.jaxis.which]->SetAxisValue(event.jaxis.axis);
				break;
			case SDL_JOYHATMOTION:
				gamepads[event.jhat.which]->SetPadValue(event.jhat.hat);
			case SDL_WINDOWEVENT:
				if(event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED){
					RenderEngine::OnResize(event.window.data1, event.window.data2);
				}
				break;
			default:
				break;
		}
	}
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

int InputManager::GetMouseWheelX(){
	return mouseWheelX;
}

int InputManager::GetMouseWheelY(){
	return mouseWheelY;
}

short InputManager::GetGamepadAxis(const unsigned int gamepad_, const int axis_){
	if(gamepad_ >= gamepads.size()){
		return 0;
	}

	if(axis_ >= gamepads[gamepad_]->axes.size()){
		return 0;
	}

	short axisValue = gamepads[gamepad_]->axes[axis_];
	if(axisValue < Gamepad::deadZone && axisValue > -Gamepad::deadZone){
		return 0;
	}

	return axisValue;
}

Uint8 InputManager::GetGamepadDPad(const unsigned int gamepad_, const int padIndex_){
	if(gamepad_ >= gamepads.size()){
		return SDL_HAT_CENTERED;
	}

	if(padIndex_ >= gamepads[gamepad_]->pads.size()){
		return SDL_HAT_CENTERED;
	}

	return gamepads[gamepad_]->pads[padIndex_];
}

bool InputManager::GetGamepadButtonDown(const unsigned int gamepad_, const unsigned int button_){
	return gamepads[gamepad_]->buttonsDown.find(button_) != gamepads[gamepad_]->buttonsDown.end();
}

bool InputManager::GetGamepadButtonUp(const unsigned int gamepad_, const unsigned int button_){
	return gamepads[gamepad_]->buttonsUp.find(button_) != gamepads[gamepad_]->buttonsUp.end();
}

bool InputManager::GetGamepadButtonHeld(const unsigned int gamepad_, const unsigned int button_){
	return gamepads[gamepad_]->buttonsHeld.find(button_) != gamepads[gamepad_]->buttonsHeld.end();
}

bool InputManager::AddGamepad(const unsigned int index){
	Gamepad* gamepad = new Gamepad();
	if(gamepad->Open(index) == false){
		Debug::LogError("Gamepad could not be created!", __FILE__, __LINE__);
		return false;
	}

	gamepads.push_back(gamepad);
	return true;
}

void InputManager::RemoveGamepad(const unsigned int index){
	_ASSERT(index >= 0);
	_ASSERT(index < gamepads.size());

	delete gamepads[index];
	gamepads[index] = nullptr;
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