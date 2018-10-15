#include "ScriptManager.h"

#include <vector>

#include "../Core/SceneManager.h"
#include "Script.h"

using namespace PizzaBox;

std::vector<Script*> ScriptManager::scripts;

bool ScriptManager::Initialize(){
	return true;
}

void ScriptManager::Destroy(){
}

void ScriptManager::RegisterScript(Script* script_){
	_ASSERT(script_ != nullptr);
	scripts.push_back(script_);
}

void ScriptManager::UnregisterScript(Script* script_){
	_ASSERT(script_ != nullptr);
	scripts.erase(std::remove(scripts.begin(), scripts.end(), script_), scripts.end());
}

void ScriptManager::Update(const float deltaTime_){
	for(Script* script : scripts){
		if(script->GetEnable()){
			if(!script->HasStarted()){
				script->OnStart();
				script->hasStarted = true;
			}

			script->Update(deltaTime_);
		}
	}
}