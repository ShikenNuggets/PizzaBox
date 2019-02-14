#include "Script.h"

#include "ScriptManager.h"

using namespace PizzaBox;

Script::Script() : Component(), hasStarted(false){
}

Script::~Script(){
}

bool Script::Initialize(GameObject* go_){
	_ASSERT(go_ != nullptr);
	gameObject = go_;
	ScriptManager::RegisterScript(this);
	return true;
}

void Script::Destroy(){
	OnDestroy();
	ScriptManager::UnregisterScript(this);
}

bool Script::HasStarted(){
	return hasStarted;
}

void Script::OnStart(){
	hasStarted = true;
}

void Script::OnCollision(GameObject* other_){
}

void Script::OnCollisionExit(GameObject* other_){
}

void Script::OnUI(UIEvent event_){
}

void Script::RegisterCollisionEnter(GameObject* other_){
	_ASSERT(other_ != nullptr);
	collisionEnterQueue.push(other_);
}

void Script::RegisterCollisionExit(GameObject* other_){
	_ASSERT(other_ != nullptr);
	collisionExitQueue.push(other_);
}