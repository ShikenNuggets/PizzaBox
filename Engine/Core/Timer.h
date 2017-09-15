#ifndef TIMER_H
#define TIMER_H

#include "SDL.h"

namespace Vault{
	class Timer{
	public:
		Timer();
		~Timer();

		//C11 precautions
		//Timer(const Timer&) = delete;
		//Timer(Timer&&) = delete;
		//Timer& operator=(const Timer&) = delete;
		//Timer& operator=(Timer&&) = delete;

		void Start();
		void UpdateFrameTicks();
		float GetDeltaTime() const;
		unsigned int GetSleepTime(const unsigned int fps) const;
	private:
		unsigned int prevTicks;
		unsigned int currTicks;
	};
}

#endif