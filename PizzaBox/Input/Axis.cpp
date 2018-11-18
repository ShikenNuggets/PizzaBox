#include "Axis.h"

#include "InputManager.h"
#include "../Graphics/RenderEngine.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

Axis::Axis() : negativeKey(nullptr), positiveKey(nullptr), mouse(nullptr), scrollWheel(nullptr), gamepadIndex(0), gamepadDeadZone(8000), gamepadAxis(nullptr), padType(nullptr), padIndex(nullptr), oldMousePos(){
}

Axis::~Axis(){
	if(negativeKey != nullptr){
		delete negativeKey;
		negativeKey = nullptr;
	}

	if(positiveKey != nullptr){
		delete positiveKey;
		positiveKey = nullptr;
	}

	if(mouse != nullptr){
		delete mouse;
		mouse = nullptr;
	}

	if(scrollWheel != nullptr){
		delete scrollWheel;
		scrollWheel = nullptr;
	}

	if(gamepadAxis != nullptr){
		delete gamepadAxis;
		gamepadAxis = nullptr;
	}

	if(padIndex != nullptr){
		delete padIndex;
		padIndex = nullptr;
	}
}

void Axis::SetKeyInput(const SDL_Keycode positive_, const SDL_Keycode negative_){
	#ifdef _DEBUG
	if(positive_ == negative_){
		Debug::LogWarning("Positive and negative keys are the same, axis value will always be zero!", __FILE__, __LINE__);
	}
	#endif //_DEBUG


	negativeKey = new SDL_Keycode(negative_);
	positiveKey = new SDL_Keycode(positive_);
}

void Axis::SetMouseAxis(const AxisType type_){
	mouse = new AxisType(type_);
}

void Axis::SetMouseAxis(const unsigned int type_) {
	mouse = new AxisType(static_cast<AxisType>(type_));
}

void Axis::SetScrollAxis(const AxisType type_){
	scrollWheel = new AxisType(type_);
}

void Axis::SetScrollAxis(const unsigned int type_) {
	scrollWheel = new AxisType(static_cast<AxisType>(type_));
}

void Axis::SetGamepadAxis(const unsigned int gamepadIndex_, const unsigned int axis_, const float deadzone){
	_ASSERT(deadzone > 0.0f);
	_ASSERT(deadzone < 1.0f);

	gamepadIndex = gamepadIndex_;
	gamepadDeadZone = deadzone;
	gamepadAxis = new unsigned int(axis_);
}

void Axis::SetGamepadPad(const unsigned int gamepadIndex_, const AxisType type_, const unsigned int pad_){
	gamepadIndex = gamepadIndex_;
	padType = new AxisType(type_);
	padIndex = new unsigned int(pad_);
}

void Axis::SetGamepadPad(const unsigned int gamepadIndex_, const unsigned int type_, const unsigned int pad_) {
	gamepadIndex = gamepadIndex_;
	padType = new AxisType(static_cast<AxisType>(type_));
	padIndex = new unsigned int(pad_);
}

float Axis::GetAxis(){
	if(negativeKey != nullptr && positiveKey != nullptr){
		bool posValue = InputManager::GetKeyHeld(*positiveKey);
		bool negValue = InputManager::GetKeyHeld(*negativeKey);

		if(posValue && !negValue){
			return 1.0f;
		}else if(!posValue && negValue){
			return -1.0f;
		}
	}

	if(mouse != nullptr){
		ScreenCoordinate screenSize = RenderEngine::ScreenSize();
		ScreenCoordinate currentMousePos = InputManager::GetMousePosition();
		int mouseDeltaX = static_cast<int>(currentMousePos.x) - static_cast<int>(oldMousePos.x);
		int mouseDeltaY = static_cast<int>(currentMousePos.y) - static_cast<int>(oldMousePos.y);
		oldMousePos = currentMousePos;

		if(*mouse == AxisType::X && mouseDeltaX != 0){
			Debug::Log(std::to_string(mouseDeltaX));
			return static_cast<float>(mouseDeltaX) / static_cast<float>(screenSize.x);
		}else if(*mouse == AxisType::Y && mouseDeltaY != 0){
			return static_cast<float>(mouseDeltaY) / static_cast<float>(screenSize.y);
		}
	}

	if(scrollWheel != nullptr){
		int wheelValue = 0;

		//Calculate mouse scroll wheel
		if(*scrollWheel == AxisType::X){
			wheelValue = InputManager::GetMouseWheelX();
		}else{
			wheelValue = InputManager::GetMouseWheelY();
		}

		if(wheelValue != 0){
			return static_cast<float>(wheelValue);
		}
	}

	if(gamepadAxis != nullptr){
		short axisValue = InputManager::GetGamepadAxis(gamepadIndex, *gamepadAxis);
		float f = static_cast<float>(axisValue) / 32'768;
		if(f > gamepadDeadZone || f < -gamepadDeadZone){
			return f;
		}
	}

	if(padIndex != nullptr){
		Uint8 padValue = InputManager::GetGamepadDPad(gamepadIndex, *padIndex);
		if(*padType == AxisType::X){
			switch(padValue){
				case SDL_HAT_LEFT:
				case SDL_HAT_LEFTUP:
				case SDL_HAT_LEFTDOWN:
					return -1.0f;
					break;
				case SDL_HAT_RIGHT:
				case SDL_HAT_RIGHTUP:
				case SDL_HAT_RIGHTDOWN:
					return 1.0f;
					break;
				default:
					break;
			}
		}else if(*padType == AxisType::Y){
			switch(padValue){
				case SDL_HAT_UP:
				case SDL_HAT_LEFTUP:
				case SDL_HAT_RIGHTUP:
					return 1.0f;
					break;
				case SDL_HAT_DOWN:
				case SDL_HAT_LEFTDOWN:
				case SDL_HAT_RIGHTDOWN:
					return -1.0f;
					break;
				default:
					break;
			}
		}
	}

	return 0.0f;
}