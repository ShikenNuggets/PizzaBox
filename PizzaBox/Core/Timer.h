#ifndef TIMER_H
#define TIMER_H

#include "SDL.h"

namespace PizzaBox{
	class Timer{
	public:
		Timer();
		~Timer();

		void Start(const unsigned int fps_);
		void UpdateFrameTicks();
		float GetDeltaTime() const;
		void Delay();
	private:
		unsigned int prevTicks;
		unsigned int currTicks;
		unsigned int frameRate; //In frames per second

		unsigned int GetSleepTime() const;
	};
}

#endif //!TIMER_H