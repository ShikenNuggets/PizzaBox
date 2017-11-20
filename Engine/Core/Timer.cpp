#include "Timer.h"

using namespace Vault;

Timer::Timer() : prevTicks(0), currTicks(0), frameRate(0){
}

Timer::~Timer(){
}

void Timer::Start(const unsigned int fps_){
	frameRate = fps_;
	prevTicks = SDL_GetTicks();
	currTicks = SDL_GetTicks();
}

void Timer::UpdateFrameTicks(){
	prevTicks = currTicks;
	currTicks = SDL_GetTicks();
}

float Timer::GetDeltaTime() const{
	float deltaTime = static_cast<float>(currTicks - prevTicks) / 1000.0f;

	//If the actual change in time is more than a tenth of a second, then just use 1/10 as the deltaTime
	//This is to prevent time-related glitches in the event of hitting a breakpoint, a window event, a lag spike, etc
	//The actual value here is somewhat arbitrary, but to maximize its effect it should be somewhere between 1/5 and 1/20
	//If it's too low it'll affect normal framerates, and if it's too high it won't be effective enough
	if(deltaTime > 1.0f / 10.0f){
		deltaTime = 1.0f / 10.0f;
	}

	return deltaTime;
}

void Timer::Delay(){
	SDL_Delay(GetSleepTime());
}

unsigned int Timer::GetSleepTime() const{
	//If the framerate is 0, this is treated as an unlimited framerate
	//This also has the added benefit of preventing a division by 0 on the next line
	if(frameRate == 0){
		return 0;
	}

	unsigned int msPerFrame = 1000 / frameRate;

	if(msPerFrame == 0){
		return 0;
	}

	unsigned int sleepTime = msPerFrame - (SDL_GetTicks() - currTicks);
	if(sleepTime > msPerFrame){
		return msPerFrame;
	}

	return sleepTime;
}