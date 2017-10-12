#ifndef DEBUG_H
#define DEBUG_H

#include <map>
#include <string>
#include <iostream>
#include "Profiler.h"

using namespace std;

namespace Vault {
	class Debug {
	public:
		static bool Initialize();
		static void Destroy();
		static void Log(string log);
		static void LogWarning(string warning);
		static void LogError(string error);
		static void DisplayFatalErrorMessage(string title, string Message);
		static void StartProfiling(string);
		static float EndProfiling(string);
		

	private:
		static map<string, Profiler*> profilers;

		static void WriteLogFile(const char* message);

		Debug(const Debug&) = delete;
		Debug(Debug&&) = delete;
		Debug& operator=(const Debug&) = delete;
		Debug& operator=(Debug&&) = delete;

	};
}
#endif //!DEBUG_H

