#include "TimerSubsystems.h"

using namespace Vault;

//Initialize static variables here
unsigned int TimerSubsystems::frameRate = 0;
float TimerSubsystems::timeScale = 1.0f;
unsigned int TimerSubsystems::prevTicks = 0;
unsigned int TimerSubsystems::currTicks = 0;

bool TimerSubsystems::Initialize(unsigned int tfr = 0) {	//TFR = Target FrameRate
	frameRate = tfr;s
	return true;
}
void TimerSubsystems::Destroy() {

}

void TimerSubsystems::Start() {
	prevTicks = SDL_GetTicks();
	currTicks = SDL_GetTicks();
}

float TimerSubsystems::DeltaTime() {
	return RealDeltaTime() * timeScale;
}
void TimerSubsystems::UpdateFrameTicks() {
	prevTicks = currTicks;
	currTicks = SDL_GetTicks();
}
float TimerSubsystems::RealDeltaTime() {
	float deltaTime = static_cast<float>(currTicks - prevTicks) / 1000.0f;
	if (deltaTime > 1.0f / 10.0f) {
		deltaTime = 1.0f / 10.0f;
	}
	return deltaTime;
}
void TimerSubsystems::Delay() {
	SDL_Delay(GetSleepTime());
}
void TimerSubsystems::SetFrameRate(const unsigned int target) {
	frameRate = target;
}
unsigned int TimerSubsystems::GetSleepTime() {
	//If the framerate is 0, this is treated as an unlimited framerate
	//This also prevents a division by 0 on the next line
	if (frameRate == 0) {
		return 0;
	}
	unsigned int msPerFrame = 1000 / frameRate;
	if (msPerFrame == 0) {
		return 0;
	}

	unsigned int sleepTime = msPerFrame - (SDL_GetTicks() - currTicks);
	if (sleepTime > msPerFrame) {
		return msPerFrame;
	}

	return sleepTime;
}
void TimerSubsystems::SetTimeScale(const float scale) {
	timeScale = scale;
}