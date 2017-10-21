#include "Profiler.h"

#include <chrono>
#include <cmath>

#include <SDL.h>

#include "Debug.h"

using namespace Vault;

Profiler::Profiler(std::string name_) : name(name_), startTime(0), times(std::vector<float>()), isProfiling(false){
}

Profiler::~Profiler(){
	float totalTime = 0;

	for(float t : times){
		totalTime += t;
	}

	float averageTime = totalTime / static_cast<float>(times.size());

	Debug::Log("Average Time for " + name + ": " + std::to_string(averageTime) + " ms");
	Debug::Log("Number of times " + name + " was ran: " + std::to_string(times.size()));
}

void Profiler::StartProfiling(){
	if(isProfiling){
		return;
	}

	startTime = std::chrono::high_resolution_clock::now().time_since_epoch().count();

	isProfiling = true;
}

float Profiler::EndProfiling(){
	if(!isProfiling){
		return 0.0f;
	}

	long long currentTime = std::chrono::high_resolution_clock::now().time_since_epoch().count();
	float timeTaken = static_cast<float>(currentTime - startTime) / 1000000.0f; //Converts the change in time to milliseconds

	//Debug::Log(std::to_string(timeTaken));

	times.push_back(timeTaken);

	isProfiling = false;

	return timeTaken;
}

bool Profiler::IsProfiling(){
	return isProfiling;
}