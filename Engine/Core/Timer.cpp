#include "Timer.h"

using namespace Vault;

Timer::Timer() : prevTicks(0), currTicks(0), frameRate(0){
}

Timer::~Timer(){
}

void Timer::Start(unsigned int fps_){
	frameRate = fps_;
	prevTicks = SDL_GetTicks();
	currTicks = SDL_GetTicks();
}

void Timer::UpdateFrameTicks(){
	prevTicks = currTicks;
	currTicks = SDL_GetTicks();
}

float Timer::GetDeltaTime() const{
	return (currTicks - prevTicks) / 1000.0f;
}

void Timer::Delay(){
	SDL_Delay(GetSleepTime());
}

unsigned int Timer::GetSleepTime() const{
	//If the framerate is 0, this is treated as an unlimited framerate
	//This also has the added benefit of preventing a division by 0 error on the next line
	if(frameRate == 0){
		return 0;
	}

	unsigned int milliSecsPerFrame = 1000 / frameRate;

	if(milliSecsPerFrame == 0){
		return 0;
	}

	unsigned int sleepTime = milliSecsPerFrame - (SDL_GetTicks() - currTicks);
	if(sleepTime > milliSecsPerFrame){
		return milliSecsPerFrame;
	}

	return sleepTime;
}