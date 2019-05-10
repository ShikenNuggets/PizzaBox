#ifndef DEBUG_H
#define DEBUG_H

#include <map>
#include <string>

#include "Profiler.h" 
#include "Graphics/Color.h"
#include "Math/Vector.h"
 
//Forward declarations
typedef unsigned int GLenum;
typedef unsigned int GLuint;
typedef int GLsizei;
typedef char GLchar;

namespace PizzaBox{
	//More forward declarations
	class Camera;
	class RayManager;

	//How many times the Ray gets set/how many times Debug::DrawRayCast() gets called
	enum class RayMode{
		Permanent, //Only get called once such as scene init
		Repeat //Gets called in an update or render
	};

	class Debug{
	public:
		static void Initialize();
		static void Destroy();

		static void Log(const std::string& log_, const std::string& file_, int line_);
		static void Log(const std::string& log_);

		static void LogWarning(const std::string& warning_, const std::string& file_, int line_);
		static void LogWarning(const std::string& warning_);

		static void LogError(const std::string& error_, const std::string& file_, int line_);
		static void LogError(const std::string& error_);

		static void DisplayFatalErrorMessage(const std::string& title_, const std::string& message_);

		static void StartProfiling(const std::string& profilerName_);
		static double EndProfiling(const std::string& profilerName_);
		static Profiler* GetProfiler(const std::string& profiler_);

		static bool InitializeRays();
		static void CastRay(const Vector3& startPoint_, const Vector3& direction_, RayMode mode_, float length_ = 20.0f, const Color& color_ = Color::White);
		static void CastRayPoints(const Vector3& startPoint_, const Vector3& endPoint_, RayMode mode_, const Color& color_ = Color::White);
		static void DrawRayCast(Camera* camera_);
		static void OnSceneChange();
		static void DestroyRays();

		static void __stdcall GLDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* userParam);

		//Delete unwanted compiler generated constructors, destructor and assignment operators
		
		Debug(const Debug&) = delete;
		Debug(Debug&&) = delete;
		Debug& operator=(const Debug&) = delete;
		Debug& operator=(Debug&&) = delete;
		

	private:
		Debug();
		~Debug();

		static Debug* instance;

		std::map<const std::string, Profiler*> profilers;
		RayManager* rayManager;

		static void WriteLogFile(const std::string& message_, const std::string& file_, int line_);
		static void WriteLogFile(const std::string& message_);
		static std::string GetFileName(const std::string& path_); 
	};
}

#endif //!DEBUG_H