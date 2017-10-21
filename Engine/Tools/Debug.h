#ifndef DEBUG_H
#define DEBUG_H

#include <iostream>
#include <string>
#include <map>

#include "Profiler.h"

namespace Vault{
	class Debug{
	public:
		static bool Initialize();
		static void Destroy();

		static void Log(std::string log);
		static void LogWarning(std::string warning);
		static void LogError(std::string error);
		static void DisplayFatalErrorMessage(std::string title, std::string message_);

		static void StartProfiling(std::string profilerName_);
		static float EndProfiling(std::string profilerName_);
	private:
		//Delete unwanted compiler generated constructors, destructor and assignment operators
		Debug() = delete;
		Debug(const Debug&) = delete;
		Debug(Debug&&) = delete;
		Debug& operator=(const Debug&) = delete;
		Debug& operator=(Debug&&) = delete;
		~Debug() = delete;

		static std::map<std::string, Profiler*> profilers;

		static void WriteLogFile(std::string message);
	};
}

#endif //!DEBUG_H