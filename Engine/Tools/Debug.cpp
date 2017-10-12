#include "Debug.h"
#include "SDL.h"
#include <fstream>

using namespace Vault;
using namespace std;

bool Debug::Initialize() {
	if (SDL_Init(0) < 0) {
		fprintf(stderr, "Couldn't initialize SDL: %s\n", SDL_GetError());
		return false;
	}
	return true;
}
void Debug::Destroy() {}
void Debug::Log(string log) {
	cout << "\n// " << log << endl;
	string message = "Logged: " + log;
	WriteLogFile(message.c_str());
}
void Debug::LogWarning(string warning) {
	cout << "\nWarning: " << warning << " !" << endl;
	string message = "Warning: " + warning;
	WriteLogFile(message.c_str());
}
void Debug::LogError(string error) {
	cout << "\nError: " << error << " !" << endl;
	string message = "Error: " + error;
	WriteLogFile(message.c_str());
}
void Debug::DisplayFatalErrorMessage(string title, string Message) {
	int success = SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title.c_str(), Message.c_str(),NULL);
	if (success == -1) {
		printf("Error Presenting MessageBox: %s\n", SDL_GetError());
	}
	string message = title + ": " + Message;
	WriteLogFile(message.c_str());
}
void Debug::StartProfiling(string) {
}
float Debug::EndProfiling(string) {
	return 0.0f;
}
void Debug::WriteLogFile(const char* message)
{
	#ifdef _DEBUG
		ofstream logFile;
		logFile.open("log.txt", std::ofstream::app);
		logFile << message;
		logFile.close();
	#endif



}