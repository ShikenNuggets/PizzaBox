#include "EngineStats.h"

using namespace PizzaBox;

std::map<std::string, float> EngineStats::floatStats;
std::map<std::string, long long> EngineStats::intStats;
std::map<std::string, std::string> EngineStats::stringStats;

bool EngineStats::Initialize(){
	_ASSERT(floatStats.size() == 0);
	_ASSERT(intStats.size() == 0);
	_ASSERT(stringStats.size() == 0);

	return true;
}

void EngineStats::Destroy(){
	floatStats.clear();
	intStats.clear();
	stringStats.clear();
}

float EngineStats::GetFloat(std::string key_){
	_ASSERT(floatStats.find(key_) != floatStats.end());
	return floatStats[key_];
}

long long EngineStats::GetInt(std::string key_){
	_ASSERT(intStats.find(key_) != intStats.end());
	return intStats[key_];
}

std::string EngineStats::GetString(std::string key_){
	_ASSERT(stringStats.find(key_) != stringStats.end());
	return stringStats[key_];
}

void EngineStats::AddToFloat(std::string key_, float add_){
	if(floatStats.find(key_) == floatStats.end()){
		floatStats.insert(std::make_pair(key_, add_));
	}else{
		floatStats[key_] += add_;
	}
}

void EngineStats::AddToInt(std::string key_, long long add_){
	if(intStats.find(key_) == intStats.end()){
		intStats.insert(std::make_pair(key_, add_));
	}else{
		intStats[key_] += add_;
	}
}

void EngineStats::SetFloat(std::string key_, float value_){
	if(floatStats.find(key_) == floatStats.end()){
		floatStats.insert(std::make_pair(key_, value_));
	}else{
		floatStats[key_] = value_;
	}
}

void EngineStats::SetInt(std::string key_, long long value_){
	if(intStats.find(key_) == intStats.end()){
		intStats.insert(std::make_pair(key_, value_));
	}else{
		intStats[key_] = value_;
	}
}

void EngineStats::SetString(std::string key_, std::string value_){
	if(stringStats.find(key_) == stringStats.end()){
		stringStats.insert(std::make_pair(key_, value_));
	}else{
		stringStats[key_] = value_;
	}
}