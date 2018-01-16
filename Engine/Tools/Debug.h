#ifndef DEBUG_H
#define DEBUG_H

#include <iostream>
#include <string>
#include <map>
#include "../Math/Vector3.h"
#include "../Graphics/Color.h"

#include "Profiler.h"

namespace Vault{
	class Debug{
	public:
		static bool Initialize();
		static void Destroy();

		static inline void Log(const std::string log){
			#ifdef _DEBUG
			std::cout << log << std::endl;
			WriteLogFile(log);
			#endif //_DEBUG
		}

		static inline void LogWarning(const std::string warning){
			#ifdef _DEBUG
			std::cout << "Warning: " << warning << std::endl;
			WriteLogFile("Warning: " + warning);
			#endif //_DEBUG
		}

		static inline void LogError(const std::string error){
			#ifdef _DEBUG
			std::cout << "Error: " << error << std::endl;
			WriteLogFile("Error: " + error);
			#endif //_DEBUG
		}

		static void DisplayFatalErrorMessage(const std::string title, const std::string message_);

		static void StartProfiling(const std::string profilerName_);
		static double EndProfiling(const std::string profilerName_);

		static void DrawRayCast(const Vector3& point1, const int length = 20, const Color& color = Color(1.0f, 0.0f, 0.0f));
	private:
		//Delete unwanted compiler generated constructors, destructor and assignment operators
		Debug() = delete;
		Debug(const Debug&) = delete;
		Debug(Debug&&) = delete;
		Debug& operator=(const Debug&) = delete;
		Debug& operator=(Debug&&) = delete;
		~Debug() = delete;

		static std::map<const std::string, Profiler*> profilers;

		static void WriteLogFile(const std::string& message);
	};
}

#endif //!DEBUG_H