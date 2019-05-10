#include "EngineStats.h"

#include <rttr/registration.h>

#include "Debug.h"
#include "Math/Math.h"

using namespace PizzaBox;

EngineStats* EngineStats::instance = nullptr;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<EngineStats>("EngineStats")
		.method("Initialize", &EngineStats::Initialize)
		.method("Destroy", &EngineStats::Destroy)
		.method("Update", &EngineStats::Update)
		.method("GetFloat", &EngineStats::GetFloat)
		.method("GetInt", &EngineStats::GetInt)
		.method("GetString", &EngineStats::GetString)
		.method("AddToFloat", &EngineStats::AddToFloat)
		.method("AddToInt", &EngineStats::AddToInt)
		.method("SetFloat", &EngineStats::SetFloat)
		.method("SetInt", &EngineStats::SetInt)
		.method("SetString", &EngineStats::SetString);
}
#pragma warning( pop )

EngineStats::EngineStats() : updateTimer(0.0f), fpsCurrent(0.0f), frameCount(0), floatStats(), intStats(), stringStats(){
	floatStats["Current FPS"] = 0.0f;
	floatStats["Average FPS"] = 0.0f;
	floatStats["Current Frame Time"] = 0.0f;
	floatStats["Average Frame Time"] = 0.0f;
	intStats["Total Frame Count"] = 0;
}

EngineStats::~EngineStats(){
}

void EngineStats::Initialize(){
	_ASSERT(instance == nullptr); //EngineStats must not already exist
	instance = new EngineStats();
}

void EngineStats::Destroy(){
	if(instance != nullptr){
		delete instance;
		instance = nullptr;
	}
}

void EngineStats::Update(float deltaTime_){
	_ASSERT(instance != nullptr); //EngineStats must exist

	AddToInt("Total Frame Count", 1);

	if(Debug::GetProfiler("Main Game Loop") != nullptr){
		SetFloat("Current Frame Time", static_cast<float>(Debug::GetProfiler("Main Game Loop")->GetNewestValue()));
		SetFloat("Average Frame Time", static_cast<float>(Debug::GetProfiler("Main Game Loop")->GetAverage()));
	}

	if(!Math::NearZero(deltaTime_)){
		SetFloat("Current FPS", 1.0f / deltaTime_);
	}else{
		SetFloat("Current FPS", 0.0f);
	}

	instance->updateTimer += deltaTime_;
	if(instance->updateTimer >= 1.0f){
		if(Math::NearZero(instance->fpsCurrent) || instance->frameCount <= 0){
			SetFloat("Average FPS", 0.0f);
		}else{
			SetFloat("Average FPS", instance->fpsCurrent / instance->frameCount);
		}
		
		instance->fpsCurrent = 0.0f;
		instance->frameCount = 0;
		instance->updateTimer -= 1.0f;
	}else if(!Math::NearZero(deltaTime_)){
		instance->fpsCurrent += 1.0f / deltaTime_;
		instance->frameCount++;
	}
}

float EngineStats::GetFloat(const std::string& key_){
	_ASSERT(instance != nullptr); //EngineStats must exist
	_ASSERT(instance->floatStats.find(key_) != instance->floatStats.end()); //Key must exist
	return instance->floatStats[key_];
}

long long EngineStats::GetInt(const std::string& key_){
	_ASSERT(instance != nullptr); //EngineStats must exist
	_ASSERT(instance->intStats.find(key_) != instance->intStats.end()); //Key must exist
	return instance->intStats[key_];
}

std::string EngineStats::GetString(const std::string& key_){
	_ASSERT(instance != nullptr); //EngineStats must exist
	_ASSERT(instance->stringStats.find(key_) != instance->stringStats.end()); //Key must exist
	return instance->stringStats[key_];
}

void EngineStats::AddToFloat(const std::string& key_, float add_){
	_ASSERT(instance != nullptr); //EngineStats must exist
	if(instance->floatStats.find(key_) == instance->floatStats.end()){
		instance->floatStats.insert(std::make_pair(key_, add_));
	}else{
		instance->floatStats[key_] += add_;
	}
}

void EngineStats::AddToInt(const std::string& key_, long long add_){
	_ASSERT(instance != nullptr); //EngineStats must exist
	if(instance->intStats.find(key_) == instance->intStats.end()){
		instance->intStats.insert(std::make_pair(key_, add_));
	}else{
		instance->intStats[key_] += add_;
	}
}

void EngineStats::SetFloat(const std::string& key_, float value_){
	_ASSERT(instance != nullptr); //EngineStats must exist
	if(instance->floatStats.find(key_) == instance->floatStats.end()){
		instance->floatStats.insert(std::make_pair(key_, value_));
	}else{
		instance->floatStats[key_] = value_;
	}
}

void EngineStats::SetInt(const std::string& key_, long long value_){
	_ASSERT(instance != nullptr); //EngineStats must exist
	if(instance->intStats.find(key_) == instance->intStats.end()){
		instance->intStats.insert(std::make_pair(key_, value_));
	}else{
		instance->intStats[key_] = value_;
	}
}

void EngineStats::SetString(const std::string& key_, const std::string& value_){
	_ASSERT(instance != nullptr); //EngineStats must exist
	if(instance->stringStats.find(key_) == instance->stringStats.end()){
		instance->stringStats.insert(std::make_pair(key_, value_));
	}else{
		instance->stringStats[key_] = value_;
	}
}