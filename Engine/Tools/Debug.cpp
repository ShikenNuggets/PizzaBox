#include "Debug.h"

#include <iostream>
#include <fstream>

#include <SDL.h>

using namespace Vault;

std::map<std::string, Profiler*> Debug::profilers = std::map<std::string, Profiler*>();

bool Debug::Initialize(){
#ifdef _DEBUG
	std::ofstream logFile;
	logFile.open("log.txt");

	if(logFile.is_open()){
		logFile << "Vault Engine - Log" << std::endl << std::endl;
	}else{
		std::cout << "Warning: Log file could not be opened. Logs may not be outputted to it correctly." << std::endl;
	}

	logFile.close();
#endif //_DEBUG

	return true;
}

void Debug::Destroy(){
	for(std::pair<std::string, Profiler*> p : profilers){
		p.second->EndProfiling();
		delete p.second;
		p.second = nullptr;
	}

	profilers.clear();
}

void Debug::Log(std::string log){
	std::cout << log << std::endl;
	WriteLogFile(log);
}

void Debug::LogWarning(std::string warning){
	std::cout << "Warning: " << warning << std::endl;
	WriteLogFile("Warning: " + warning);
}

void Debug::LogError(std::string error) {
	std::cout << "Error: " << error << std::endl;
	WriteLogFile("Error: " + error);
}

void Debug::DisplayFatalErrorMessage(std::string title, std::string message){
	std::string spacedMessage = message + "         \n         "; //Extra spacing at the end to prevent text from getting cut off
	int success = SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title.c_str(), spacedMessage.c_str(), NULL);
	if(success != 0){
		LogError(std::string("MessageBox could not be shown. SDL Error: ") + SDL_GetError());
		LogError(message);
	}

	WriteLogFile(title + ": " + message);
}

void Debug::WriteLogFile(std::string message){
#ifdef _DEBUG
	std::ofstream logFile;
	logFile.open("log.txt", std::ofstream::app);

	if(logFile.is_open()){
		logFile << message << std::endl;
	}

	logFile.close();
#endif
}

void Debug::StartProfiling(std::string profilerName){
	if(profilers.find(profilerName) == profilers.end()){
		//Key was not found, must create it first
		profilers.insert(std::pair<std::string, Profiler*>(profilerName, new Profiler(profilerName)));
	}

	if(!profilers.at(profilerName)->IsProfiling()){
		profilers.at(profilerName)->StartProfiling();
	}
}

double Debug::EndProfiling(std::string profilerName){
	if(profilers.find(profilerName) == profilers.end()){
		//Key was not found, ID10T Error
		LogWarning("You have to start a profiler before stopping it, moron.");
		return 0.0f;
	}

	if(!profilers.at(profilerName)->IsProfiling()){
		//Another ID10T error
		LogWarning("You have to start a profiler before stopping it, moron.");
		return 0.0f;
	}

	double timeInMilliseconds = profilers.at(profilerName)->EndProfiling();
	return timeInMilliseconds / 1000.0;
}