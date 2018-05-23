#include "Config.h"

#include <iostream>
#include <fstream>
#include <algorithm>

#include "../Tools/Debug.h"
#include "FileSystem.h"

using namespace PizzaBox;

std::map<std::string, ConfigSetting<int>> Config::ints;
std::map<std::string, ConfigSetting<bool>> Config::bools;
std::map<std::string, ConfigSetting<float>> Config::floats;

bool Config::Initialize(){
	//Create all necessary config options and set default values for them
	SetDefaults();

	std::fstream configFile;
	configFile.open("config.ini", std::ios::in || std::ios::out);

	if(configFile.is_open()){
		//If the file was opened succesfully then we know that the file exists
		configFile.close();
		//Read the settings from the INI file
		ReadINI();
		//Rewrite the INI file just in case
		WriteINI();
	}else{
		configFile.close();
		//If the file doesn't exist then rewrite it
		WriteINI();
	}

	return true;
}

void Config::Destroy(){
	ints.clear();
	bools.clear();
	floats.clear();
}

void Config::SetDefaults(){
	_ASSERT(ints.empty());
	_ASSERT(bools.empty());
	_ASSERT(floats.empty());
	AddConfig("WindowX", 800);
	AddConfig("WindowY", 600);
	AddConfig("Fullscreen", false);
	AddConfig("TargetFPS", 60);
}

void Config::ReadINI(){
	std::map<std::string, std::string> records;
	FileSystem::ReadRecords("config.ini", records);
	for(const auto& value : records){
		//If we find the key in ints then convert the value we found to an int and set it
		if(ints.find(value.first) != ints.end()){
			ints.find(value.first)->second.value = stoi(value.second);
		}

		//If we find the key in bools then convert the value we found to an int and set it
		if(bools.find(value.first) != bools.end()){
			bools.find(value.first)->second.value = stoi(value.second);
		}

		//If we find the key in floats then convert the value we found to an int and set it
		if(floats.find(value.first) != floats.end()){
			floats.find(value.first)->second.value = stof(value.second);
		}
	}
}

void Config::WriteINI(){
	std::map<std::string, std::string> records;

	for(auto const& i : ints){
		records.insert(std::make_pair(i.first, std::to_string(i.second.value)));
	}

	for(auto const& b : bools){
		records.insert(std::make_pair(b.first, std::to_string(b.second.value)));
	}

	for(auto const& f : floats){
		records.insert(std::make_pair(f.first, std::to_string(f.second.value)));
	}

	FileSystem::WriteRecords("config.ini", records, FileSystem::WriteType::clear);
}

int Config::GetInt(std::string config_){
	//Converts the key to lowercase so that searching is not case sensitive
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);
	auto search = ints.find(config_);

	if(search == ints.end()){
		//This will happen if you search for a key that doesn't exist
		Debug::LogError("Attempted to access a config setting that hasn't been set up!", __FILE__, __LINE__);
		return 0;
	}

	return search->second.value;
}

bool Config::GetBool(std::string config_){
	//Converts the key to lowercase so that searching is not case sensitive
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);
	auto search = bools.find(config_);

	if(search == bools.end()){
		//This will happen if you search for a key that doesn't exist
		Debug::LogError("Attempted to access a config setting that hasn't been set up!", __FILE__, __LINE__);
		return false;
	}

	return search->second.value;
}

float Config::GetFloat(std::string config_){
	//Converts the key to lowercase so that searching is not case sensitive
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);
	auto search = floats.find(config_);

	if(search == floats.end()){
		//This will happen if you search for a key that doesn't exist
		Debug::LogError("Attempted to access a config setting that hasn't been set up!", __FILE__, __LINE__);
		return false;
	}

	return search->second.value;
}

void Config::SetInt(std::string config_, int value_){
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);
	//Try to find a config with this name in the map
	auto search = ints.find(config_);

	//This assertion will trigger if the config we're trying to set doesn't exist
	_ASSERT(search != ints.end());

	//Set the value of this config
	search->second.value = value_;

	//Write changes to the INI file
	WriteINI();
}

void Config::SetBool(std::string config_, bool value_){
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);
	//Try to find a config with this name in the map
	auto search = bools.find(config_);

	//This assertion will trigger if the config we're trying to set doesn't exist
	_ASSERT(search != bools.end());

	//Set the value of this config
	search->second.value = value_;

	//Write changes to the INI file
	WriteINI();
}

void Config::SetFloat(std::string config_, float value_){
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);
	//Try to find a config with this name in the map
	auto search = floats.find(config_);

	//This assertion will trigger if the config we're trying to set doesn't exist
	_ASSERT(search != floats.end());

	//Set the value of this config
	search->second.value = value_;

	//Write changes to the INI file
	WriteINI();
}

void Config::AddConfig(std::string key_, int value_){
	std::transform(key_.begin(), key_.end(), key_.begin(), ::tolower);
	ints.emplace(key_, ConfigSetting<int>(value_));
}

void Config::AddConfig(std::string key_, bool value_){
	std::transform(key_.begin(), key_.end(), key_.begin(), ::tolower);
	bools.emplace(key_, ConfigSetting<bool>(value_));
}

void Config::AddConfig(std::string key_, float value_){
	std::transform(key_.begin(), key_.end(), key_.begin(), ::tolower);
	floats.emplace(key_, ConfigSetting<float>(value_));
}