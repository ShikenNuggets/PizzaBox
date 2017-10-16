#include "Profiler.h"

#include <SDL.h>

#include "Debug.h"

using namespace Vault;

Profiler::Profiler(std::string name_) : name(name_), startTime(0), times(std::vector<unsigned int>()), isProfiling(false){
}

Profiler::~Profiler(){
	unsigned int totalTime = 0;

	for(unsigned int ui : times){
		totalTime += ui;
	}

	float averageTime = static_cast<float>(totalTime) / static_cast<float>(times.size());

	Debug::Log("Average Time for " + name + ": " + std::to_string(averageTime) + " ms");
	Debug::Log("Number of times " + name + " was ran: " + std::to_string(times.size()));
}

void Profiler::StartProfiling(){
	if(isProfiling){
		return;
	}

	startTime = SDL_GetTicks();
	isProfiling = true;
}

unsigned int Profiler::EndProfiling(){
	if(!isProfiling){
		return 0;
	}

	unsigned int currentTime = SDL_GetTicks();
	unsigned int timeTaken = currentTime - startTime;

	times.push_back(timeTaken);

	startTime = 0;
	isProfiling = false;

	return timeTaken;
}

bool Profiler::IsProfiling(){
	return isProfiling;
}