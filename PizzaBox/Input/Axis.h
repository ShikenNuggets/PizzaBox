#ifndef AXIS_H
#define AXIS_H

#include <SDL.h>

#include "../Core/ScreenCoordinate.h"

namespace PizzaBox{
	class Axis{
	public:
		enum class AxisType{
			X = 0,
			Y = 1
		};

		Axis();
		~Axis();

		void SetKeyInput(const SDL_Keycode positive_, const SDL_Keycode negative_);
		void SetMouseAxis(const AxisType type_);
		void SetMouseAxis(const unsigned int type_);
		void SetScrollAxis(const AxisType type_);
		void SetScrollAxis(const unsigned int type_);
		void SetGamepadAxis(const unsigned int gamepadIndex_, const unsigned int axis_, const float deadzone = 0.25f);
		void SetGamepadPad(const unsigned int gamepadIndex_, const AxisType type_, const unsigned int pad_ = 0);
		void SetGamepadPad(const unsigned int gamepadIndex_, const unsigned int type_, const unsigned int pad_ = 0);

		float GetAxis();

	private:
		SDL_Keycode* negativeKey;
		SDL_Keycode* positiveKey;
		AxisType* mouse;
		AxisType* scrollWheel;
		unsigned int gamepadIndex;
		float gamepadDeadZone;
		unsigned int* gamepadAxis;
		AxisType* padType;
		unsigned int* padIndex;

		ScreenCoordinate oldMousePos;
	};
}

#endif //!AXIS_H