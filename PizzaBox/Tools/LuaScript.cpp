#include "LuaScript.h"

#include "Debug.h"
#include "Core/FileSystem.h"

using namespace PizzaBox;

LuaScript::LuaScript(const std::string& filePath_) : Resource(filePath_), scriptName(){
}

LuaScript::~LuaScript(){
}

bool LuaScript::Load(){
	if(FileSystem::FileExists(fileName) == false){
		Debug::LogError("Script file [" + fileName + "] does not exist!", __FILE__, __LINE__);
		return false;
	}

	File file = File(fileName);
	if(file.GetContents().empty()){
		Debug::LogError("Script file [" + fileName + "] was empty!", __FILE__, __LINE__);
		return false;
	}

	std::string firstLine = file.GetContents()[0];
	scriptName = firstLine.substr(0, firstLine.find(" "));

	return LuaManager::EnableScript(scriptName, file.ToString());
}

void LuaScript::Unload(){
	LuaManager::DisableScript(scriptName);
	scriptName.clear();
}

bool LuaScript::HasFunction(const std::string& function_){
	_ASSERT(!scriptName.empty());
	return LuaManager::ScriptHasFunction(scriptName, function_);
}