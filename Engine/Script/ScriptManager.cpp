#include "ScriptManager.h"

#include <vector>

#include "../Core/SceneManager.h"
#include "Script.h"

using namespace Vault;

bool ScriptManager::Initialize(){
	return true;
}

void ScriptManager::Destroy(){
}

void ScriptManager::Update(float deltaTime_){
	std::vector<Script*> scriptList = SceneManager::CurrentScene()->GetComponentsInScene<Script>();

	for(Script* script : scriptList){
		if(script->GetEnable()){
			if(!script->HasStarted()){
				script->OnStart();
			}

			script->Update(deltaTime_);
		}
	}
}