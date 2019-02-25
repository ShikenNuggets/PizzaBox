#include "LuaScript.h"

#include "Core/FileSystem.h"
#include "Tools/Debug.h"
#include "Tools/LuaManager.h"

using namespace PizzaBox;

LuaScript::LuaScript(const std::string& filePath_) : Resource(filePath_){
}

LuaScript::~LuaScript(){
}

bool LuaScript::Load(){
	if(FileSystem::FileExists(fileName) == false){
		Debug::LogError("Script file [" + fileName + "] does not exist!", __FILE__, __LINE__);
		return false;
	}

	std::string fileContents = FileSystem::ReadFileToString(fileName);
	if(fileContents.empty()){
		Debug::LogError("Script file [" + fileName + "] was empty!", __FILE__, __LINE__);
		return false;
	}

	LuaManager::EnableScript(fileContents);

	return true;
}

void LuaScript::Unload(){
	//TODO
}