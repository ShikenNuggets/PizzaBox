#include "Script.h"

#include <string>

using namespace PizzaBox;

Script::Script() : Component(), hasStarted(false){
}

Script::~Script(){
}

bool Script::Initialize(GameObject* go_){
	_ASSERT(go_ != nullptr);
	gameObject = go_;
	return true;
}

void Script::Destroy(){
	OnDestroy();
}

bool Script::HasStarted(){
	return hasStarted;
}

void Script::OnStart(){
	hasStarted = true;
}

void Script::OnCollision(const GameObject* const other_){
}