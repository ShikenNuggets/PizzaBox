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

void Script::OnStart(){
	hasStarted = true;
}

bool Script::HasStarted(){
	return hasStarted;
}