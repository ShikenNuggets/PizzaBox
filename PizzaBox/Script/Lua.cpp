#include "Lua.h"

#include <rttr/registration.h>

#include "Resource/ResourceManager.h"

using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<Lua>("Lua")
		.method("Initialize", &Lua::Initialize)
		.method("Destroy", &Lua::Destroy)
		.method("HasStarted", &Lua::HasStarted)
		.method("OnStart", &Lua::OnStart)
		.method("Update", &Lua::Update)
		.method("OnDestroy", &Lua::OnDestroy)
		.method("OnCollision", &Lua::OnCollision)
		.method("OnCollisionStay", &Lua::OnCollisionStay)
		.method("OnCollisionExit", &Lua::OnCollisionExit)
		.method("OnUI", &Lua::OnUI)
		.method("RegisterCollisionEnter", &Lua::RegisterCollisionEnter)
		.method("RegisterCollisionStay", &Lua::RegisterCollisionStay)
		.method("RegisterCollisionExit", &Lua::RegisterCollisionExit);
}
#pragma warning( pop )

Lua::Lua(const std::string& script_) : scriptName(script_), script(nullptr){
	_ASSERT(!scriptName.empty());
}

Lua::~Lua(){
#ifdef _DEBUG
	if(script != nullptr){
		Debug::LogWarning("Memory leak detected in Lua Component!", __FILE__, __LINE__);
		OnDestroy();
		Destroy();
	}
#endif // _DEBUG
}

void Lua::OnStart(){
	script = ResourceManager::LoadResource<LuaScript>(scriptName);
	if(script == nullptr){
		Debug::LogError("Lua script [" + scriptName + "] could not be loaded!", __FILE__, __LINE__);
		return;
	}

	_ASSERT(script != nullptr);
	if(script->HasFunction("OnStart")){
		script->CallFunction("OnStart");
	}

	Script::OnStart();
}

void Lua::Update(const float deltaTime_){
	_ASSERT(script != nullptr);
	if(script->HasFunction("Update")){
		script->CallFunction("Update", deltaTime_);
	}

	Script::Update(deltaTime_);
}

void Lua::OnDestroy(){
	_ASSERT(script != nullptr);
	if(script->HasFunction("OnDestroy")){
		script->CallFunction("OnDestroy");
	}

	ResourceManager::UnloadResource(scriptName);
	script = nullptr;

	Script::OnDestroy();
}

void Lua::OnCollision(const CollisionInfo& info_){
	if(script->HasFunction("OnCollision")){
		script->CallFunction("OnCollision", info_);
	}

	Script::OnCollision(info_);
}

void Lua::OnCollisionStay(const CollisionInfo& info_){
	if(script->HasFunction("OnCollisionStay")){
		script->CallFunction("OnCollisionStay", info_);
	}

	Script::OnCollisionStay(info_);
}

void Lua::OnCollisionExit(GameObject* other_){
	if(script->HasFunction("OnCollisionExit")){
		script->CallFunction("OnCollisionExit", other_);
	}

	Script::OnCollisionExit(other_);
}

void Lua::OnUI(UIEvent event_){
	if(script->HasFunction("OnUI")){
		script->CallFunction("OnUI", event_);
	}

	Script::OnUI(event_);
}