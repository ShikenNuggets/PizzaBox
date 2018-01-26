#ifndef DEBUG_H
#define DEBUG_H

#include <iostream>
#include <string>
#include <map>
#include "../Math/Vector3.h"
#include "../Graphics/Color.h"
#include "Windows.h"
#include "Profiler.h"

namespace Vault{
	class Debug{
	public:
		static const HANDLE hConsole;
		static bool Initialize();
		static void Destroy();

		static inline void Log(const std::string log, const std::string file, const int line){
			#ifdef _DEBUG
			SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN);
			std::string fileName = GetFileName(file);
				std::cout << log << "\t\t\t || File:  " << fileName << ", Line: "<< line << std::endl;
				WriteLogFile(log, fileName, line);
			SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}
		static inline void Log(const std::string log) {						//log without filepath or line
			#ifdef _DEBUG
			SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN);
			std::cout << log << std::endl;
			WriteLogFile(log);
			SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}
		static inline void Log(const std::string log, const int color) {									//log with selected colour
			#ifdef _DEBUG
				SetConsoleTextAttribute(hConsole, color);
				std::cout << log << std::endl;
				WriteLogFile(log);
				SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}

		static inline void LogWarning(const std::string warning, const std::string file, const int line){
			#ifdef _DEBUG
				SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN);
				std::string fileName = GetFileName(file);
				std::cout << "Warning: " << warning << "\t\t\t || File:  " << fileName << ", Line: " << line << std::endl;
				WriteLogFile("Warning: " + warning, fileName, line);
				SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}
		static inline void LogWarning(const std::string warning) {
			#ifdef _DEBUG
				SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN);
				std::cout << "Warning: " << warning << std::endl;
				WriteLogFile("Warning: " + warning);
				SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}
		static inline void LogWarning(const std::string warning, const int color) {
			#ifdef _DEBUG
				SetConsoleTextAttribute(hConsole, color);
				std::cout << "Warning: " << warning << std::endl;
				WriteLogFile("Warning: " + warning);
				SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}

		static inline void LogError(const std::string error, const std::string file, const int line){
			#ifdef _DEBUG
			SetConsoleTextAttribute(hConsole, FOREGROUND_RED);
			std::string fileName = GetFileName(file);
			std::cout << "Error: " << error << "\t\t\t || File:  " << fileName << ", Line: " << line << std::endl;
			WriteLogFile("Error: " + error, fileName, line);
			SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}
		static inline void LogError(const std::string error) {
			#ifdef _DEBUG
				SetConsoleTextAttribute(hConsole, FOREGROUND_RED);
				std::cout << "Error: " << error << std::endl;
				WriteLogFile("Error: " + error);
				SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}
		static inline void LogError(const std::string error, const int color) {
			#ifdef _DEBUG
				SetConsoleTextAttribute(hConsole, color);
				std::cout << "Error: " << error << std::endl;
				WriteLogFile("Error: " + error);
				SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
			#endif //_DEBUG
		}

		static inline void LogDeath(const std::string warning, const std::string file, int line) {
			#ifdef _DEBUG
			std::string fileName = GetFileName(file);
			std::string logs = warning + ", File: " + fileName + ", Line: " + std::to_string(line);

			for(unsigned int i = 0; i < logs.length() && i < 255; i++){
				SetConsoleTextAttribute(hConsole, i % 8);
				std::cout << logs.at(i);
			}
			printf("\n");
			SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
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

		static void WriteLogFile(const std::string& message, const std::string file, const int line);
		static void WriteLogFile(const std::string& message);
		static std::string GetFileName(const std::string& s);
	};
}

#endif //!DEBUG_H