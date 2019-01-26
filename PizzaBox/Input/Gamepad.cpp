#include "Gamepad.h"

#include "../Tools/Debug.h"

using namespace PizzaBox;

Gamepad::Gamepad() : joystick(), axes(std::vector<short>()), pads(std::vector<Uint8>()), id(), numButtons(0), buttonsDown(std::set<Uint8>()), buttonsUp(std::set<Uint8>()), buttonsHeld(std::set<Uint8>()){
}

Gamepad::~Gamepad(){
	Close();
	axes.clear();
	pads.clear();
	buttonsDown.clear();
	buttonsUp.clear();
	buttonsHeld.clear();
}

bool Gamepad::Open(const unsigned int index){
	joystick = SDL_JoystickOpen(index);
	if(joystick == nullptr){
		Debug::LogError("Joystick could not be opened! SDL Error: " + std::string(SDL_GetError()), __FILE__, __LINE__);
		return false;
	}

	id = SDL_JoystickInstanceID(joystick);
	if(id < 0){
		Debug::LogError("Could not get JoystickInstanceID! SDL Error: " + std::string(SDL_GetError()));
		return false;
	}

	int numAxes = SDL_JoystickNumAxes(joystick);
	if(numAxes < 0){
		Debug::LogError("Could not get the number of axes for this joystick! SDL Error: " + std::string(SDL_GetError()), __FILE__, __LINE__);
		return false;
	}

	int numPads = SDL_JoystickNumHats(joystick);
	if(numPads < 0){
		Debug::LogError("Could not get the number of hats for this joystick! SDL Error: " + std::string(SDL_GetError()), __FILE__, __LINE__);
		return false;
	}

	numButtons = SDL_JoystickNumButtons(joystick);
	if(numButtons < 0){
		Debug::LogError("Could not get the number of buttons for this joystick! SDL Error: " + std::string(SDL_GetError()), __FILE__, __LINE__);
		return false;
	}

	axes = std::vector<short>(numAxes);
	std::fill(axes.begin(), axes.end(), 0);

	pads = std::vector<Uint8>(numPads);
	std::fill(pads.begin(), pads.end(), 0);

	return true;
}

void Gamepad::Close(){
	if(SDL_JoystickGetAttached(joystick)){
		SDL_JoystickClose(joystick);
	}

	joystick = nullptr;
}

void Gamepad::SetAxisValue(const unsigned int axis_){
	if(axis_ >= axes.size()){
		Debug::LogWarning("Axis index is invalid!", __FILE__, __LINE__);
		return;
	}

	SDL_ClearError(); //Clear SDL_Error in case there's an old error message

	short value = SDL_JoystickGetAxis(joystick, axis_);
	if(value == 0 && !std::string(SDL_GetError()).empty()){
		Debug::LogError("Could not get axis value! SDL Error: " + std::string(SDL_GetError()));
	}

	axes[axis_] = value;
}

void Gamepad::SetPadValue(const unsigned int pad_){
	if(pad_ >= pads.size()){
		Debug::LogWarning("Pad index is invalid!", __FILE__, __LINE__);
		return;
	}

	pads[pad_] = SDL_JoystickGetHat(joystick, pad_);
	/*if(pads[pad_] == SDL_HAT_CENTERED && !std::string(SDL_GetError()).empty()){
		Debug::LogError("Could not get pad value! SDL Error: " + std::string(SDL_GetError()));
	}*/
}

void Gamepad::Reset(){
	buttonsDown.clear();
	buttonsUp.clear();
}

void Gamepad::AddButtonDown(const Uint8 button_){
	#ifdef _DEBUG
		if(buttonsDown.find(button_) != buttonsDown.end()){
			Debug::LogWarning("Attempted to re-add gamepad button '" + std::to_string(button_) + "' to buttonsDown list!");
			return;
		}
	#endif //_DEBUG

	buttonsDown.insert(button_);
}

void Gamepad::AddButtonUp(const Uint8 button_){
	#ifdef _DEBUG
		if(buttonsUp.find(button_) != buttonsUp.end()){
			Debug::LogWarning("Attempted to re-add gamepad button '" + std::to_string(button_) + "' to buttonsUp list!", __FILE__, __LINE__);
			return;
		}
	#endif //_DEBUG

	buttonsUp.insert(button_);
}

void Gamepad::AddButtonHeld(const Uint8 button_){
	#ifdef _DEBUG
		if(buttonsHeld.find(button_) != buttonsHeld.end()){
			Debug::LogWarning("Attempted to re-add gamepad button '" + std::to_string(button_) + "' to buttonsHeld list!", __FILE__, __LINE__);
			return;
		}
	#endif //_DEBUG

	buttonsHeld.insert(button_);
}

void Gamepad::RemoveButtonHeld(const Uint8 button_){
	#ifdef _DEBUG
		if(buttonsHeld.find(button_) == buttonsHeld.end()){
			Debug::LogWarning("Attempted to remove gamepad button '" + std::to_string(button_) + "' from buttonsHeld list!", __FILE__, __LINE__);
			return;
		}
	#endif //_DEBUG

	buttonsHeld.erase(button_);
}