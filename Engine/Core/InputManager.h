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
		static Uint8 GetGamepadDPad(const unsigned int gamepad_, const int padIndex_ = 0);
		static bool GetGamepadButtonDown(const unsigned int button_);
		static bool GetGamepadButtonUp(const unsigned int button_);
		static bool GetGamepadButtonHeld(const unsigned int button_);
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
		static std::set<Uint8> gamepadButtonsDown;
		static std::set<Uint8> gamepadButtonsUp;
		static std::set<Uint8> gamepadButtonsHeld;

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

		static void AddGamepadButtonDown(Uint8 button_);
		static void AddGamepadButtonUp(Uint8 button_);
		static void AddGamepadButtonHeld(Uint8 button_);
		static void RemoveGamepadButtonDown(Uint8 button_);
		static void RemoveGamepadButtonUp(Uint8 button_);
		static void RemoveGamepadButtonHeld(Uint8 button_);
	};
}

#endif //!INPUT_MANAGER_H