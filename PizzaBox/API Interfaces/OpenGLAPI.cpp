#include "OpenGLAPI.h"

#include "Tools/Debug.h"


using namespace PizzaBox;

bool OpenGLAPI::Initalize(){
	GLenum err = glewInit();
	if(err != GLEW_OK){
		//Reinterpret cast allows us to convert a GLubyte to a const char*
		Debug::LogError("GLEW could not be initialized! GLEW Error: " + std::string(reinterpret_cast<const char*>(glewGetErrorString(err))), __FILE__, __LINE__);
		return false;
	}
	return true;
}
