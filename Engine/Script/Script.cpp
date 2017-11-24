#include "Script.h"

#include <string>

using namespace Vault;

Script::Script() : Component(){
}

Script::~Script(){
}

bool Script::Initialize(GameObject* go_){
	_ASSERT(go_ != nullptr);
	gameObject = go_;
	return true;
}

void Script::Destroy(){
}