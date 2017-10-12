#ifndef DEBUG_H
#define DEBUG_H

#include <map>
#include <string>
#include <iostream>
#include "Profiler.h"

namespace Vault {
	class Debug {
	public:
		static bool Initialize();
		static void Destroy();
		static void Log(std::string log);
		static void LogWarning(std::string warning);
		static void LogError(std::string error);
		static void DisplayFatalErrorMessage(std::string title, std::string Message);
		static void StartProfiling(std::string);
		static float EndProfiling(std::string);
		
	private:
		//static map<std::string, Profiler*> profilers;

		static void WriteLogFile(const char* message);

		Debug(const Debug&) = delete;
		Debug(Debug&&) = delete;
		Debug& operator=(const Debug&) = delete;
		Debug& operator=(Debug&&) = delete;

	};
}
#endif //!DEBUG_H

