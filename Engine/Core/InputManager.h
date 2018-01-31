#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <set>
#include <vector>

#include <SDL.h>

#include "../Input/Gamepad.h"
#include "../Core/ScreenCoordinate.h"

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
		static int GetMouseWheelX();
		static int GetMouseWheelY();

		static short GetGamepadAxis(const unsigned int gamepad_, const int axis_);
		static Uint8 GetGamepadDPad(const unsigned int gamepad_, const int padIndex_ = 0);
		static bool GetGamepadButtonDown(const unsigned int gamepad_, const unsigned int button_);
		static bool GetGamepadButtonUp(const unsigned int gamepad_, const unsigned int button_);
		static bool GetGamepadButtonHeld(const unsigned int gamepad_, const unsigned int button_);

		//Destroy unwanted compiler generated constructors, destructor and assignment operators
		InputManager() = delete;
		InputManager(const InputManager&) = delete;
		InputManager(InputManager&&) = delete;
		InputManager& operator=(const InputManager&) = delete;
		InputManager& operator=(InputManager&&) = delete;
		~InputManager() = delete;

	private:
		static std::set<SDL_Keycode> keysDown;
		static std::set<SDL_Keycode> keysUp;
		static std::set<SDL_Keycode> keysHeld;

		static std::set<Uint8> mouseButtonsDown;
		static std::set<Uint8> mouseButtonsUp;
		static std::set<Uint8> mouseButtonsHeld;

		static ScreenCoordinate mousePosition;
		static int mouseWheelX;
		static int mouseWheelY;

		static std::vector<Gamepad*> gamepads;

		static bool AddGamepad(const unsigned int index);
		static void RemoveGamepad(const unsigned int index);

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