#ifndef AXIS_H
#define AXIS_H

#include <SDL.h>

#include "../Core/ScreenCoordinate.h"

namespace Vault{
	class Axis{
	public:
		enum class AxisType{
			X,
			Y
		};

		Axis();
		~Axis();

		void SetKeyInput(const SDL_Keycode negative_, const SDL_Keycode positive_);
		void SetMouseAxis(const AxisType type_);
		void SetScrollAxis(const AxisType type_);
		void SetGamepadAxis(const unsigned int gamepadIndex_, const unsigned int axis_);
		void SetGamepadPad(const unsigned int gamepadIndex_, const AxisType type_, const unsigned int pad_ = 0);

		float GetAxis();

	private:
		SDL_Keycode* negativeKey;
		SDL_Keycode* positiveKey;
		AxisType* mouse;
		AxisType* scrollWheel;
		unsigned int gamepadIndex;
		unsigned int* gamepadAxis;
		AxisType* padType;
		unsigned int* padIndex;

		ScreenCoordinate oldMousePos;
	};
}

#endif //!AXIS_H