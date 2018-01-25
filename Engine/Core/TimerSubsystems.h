#ifndef TIMER_SUBSYSTEMS_H
#define TIMER_SUBSYSTEMS_H

#include "SDL.h"
namespace Vault {
	class TimerSubsystems {
	public:
		static bool Initialize(unsigned int);
		static void Destroy();

		static void Start();
		static float DeltaTime();
		static void UpdateFrameTicks();
		static float RealDeltaTime();
		static void Delay();
		static void SetFrameRate(const unsigned int);
		static void SetTimeScale(const float);
	private:
		static unsigned int frameRate;
		static float timeScale;
		static unsigned int prevTicks;
		static unsigned int currTicks;
		static unsigned int GetSleepTime();

		//Delete unwanted compiler generated constructors, destructors and assignment operators
		TimerSubsystems() = delete;
		TimerSubsystems(const TimerSubsystems&) = delete;
		TimerSubsystems(TimerSubsystems&&) = delete;
		TimerSubsystems& operator=(const TimerSubsystems&) = delete;
		TimerSubsystems& operator=(TimerSubsystems&&) = delete;
		~TimerSubsystems() = delete;
	};
}
#endif //!TIMER_SUBSYSTEMS_H