#ifndef GAMEPAD_H
#define GAMEPAD_H

#include <vector>
#include <set>

#include <SDL.h>

namespace Vault{
	struct Gamepad{
		static const int deadZone;

		SDL_Joystick* joystick;
		std::vector<short> axes;
		std::vector<Uint8> pads;

		Uint8 numButtons;
		std::set<Uint8> buttonsDown;
		std::set<Uint8> buttonsUp;
		std::set<Uint8> buttonsHeld;

		Gamepad();
		~Gamepad();

		bool Open(const unsigned int index);
		void Close();

		void SetAxisValue(const unsigned int axis);
		void SetPadValue(const unsigned int pad);

		void Reset();
		void AddButtonDown(const Uint8 button_);
		void AddButtonUp(const Uint8 button_);
		void AddButtonHeld(const Uint8 button_);
		void RemoveButtonHeld(const Uint8 button_);
	};
}

#endif //!GAMEPAD_H