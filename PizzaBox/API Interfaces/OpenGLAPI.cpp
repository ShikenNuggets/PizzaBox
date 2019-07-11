#include "OpenGLAPI.h"

#include "Tools/Debug.h"

using namespace PizzaBox;

std::unique_ptr<OpenGLAPI> OpenGLAPI::instance = nullptr;

OpenGLAPI::OpenGLAPI(){

}

OpenGLAPI::~OpenGLAPI(){
	
}

OpenGLAPI* OpenGLAPI::GetInstance() {
	if(instance.get() == nullptr) {
		instance.reset(new OpenGLAPI);
		instance.get()->Initalize();
	}
	return instance.get();
}

bool OpenGLAPI::Initalize(){
	unsigned int err = glewInit();
	if(err != 0){
		//Reinterpret cast allows us to convert a GLubyte to a const char*
		Debug::LogError("GLEW could not be initialized! GLEW Error: " + std::string(reinterpret_cast<const char*>(glewGetErrorString(err))), __FILE__, __LINE__);
		return false;
	}
	return true;
}