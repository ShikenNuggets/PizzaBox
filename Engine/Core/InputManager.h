#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <set>
#include <vector>

#include <SDL.h>

#include "../Core/Window.h"

namespace Vault{
	class InputManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void PollInput();

		static bool GetKeyDown(SDL_Keycode key_);
		static bool GetKeyUp(SDL_Keycode key_);
		static bool GetKeyHeld(SDL_Keycode key_);

		static bool GetMouseDown(Uint8 button);
		static bool GetMouseUp(Uint8 button);
		static bool GetMouseHeld(Uint8 button);
		static ScreenCoordinate GetMousePosition();

		static short GetGamepadAxis(const unsigned int gamepad_, const int axis_);
	private:
		//Destroy unwanted compiler generated constructors, destructor and assignment operators
		InputManager() = delete;
		InputManager(const InputManager&) = delete;
		InputManager(InputManager&&) = delete;
		InputManager& operator=(const InputManager&) = delete;
		InputManager& operator=(InputManager&&) = delete;
		~InputManager() = delete;

		static std::set<SDL_Keycode> keysDown;
		static std::set<SDL_Keycode> keysUp;
		static std::set<SDL_Keycode> keysHeld;

		static std::set<Uint8> mouseButtonsDown;
		static std::set<Uint8> mouseButtonsUp;
		static std::set<Uint8> mouseButtonsHeld;

		static ScreenCoordinate mousePosition;

		static std::vector<SDL_Joystick*> gamepads;
		static const int gamepadDeadZone;

		static void AddKeyDown(SDL_Keycode key_);
		static void AddKeyUp(SDL_Keycode key_);
		static void AddKeyHeld(SDL_Keycode key_);
		static void RemoveKeyDown(SDL_Keycode key_);
		static void RemoveKeyUp(SDL_Keycode key_);
		static void RemoveKeyHeld(SDL_Keycode key_);

		static void AddMouseButtonDown(Uint8 button_);
		static void AddMouseButtonUp(Uint8 button_);
		static void AddMouseButtonHeld(Uint8 button_);
		static void RemoveMouseButtonDown(Uint8 button_);
		static void RemoveMouseButtonUp(Uint8 button_);
		static void RemoveMouseButtonHeld(Uint8 button_);
	};
}

#endif //!INPUT_MANAGER_H