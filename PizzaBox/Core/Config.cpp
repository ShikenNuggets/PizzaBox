#include "Config.h"

#include <iostream>
#include <fstream>
#include <algorithm>

#include "../Tools/Debug.h"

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
	//Open the file for reading only
	std::fstream configFile;
	configFile.open("config.ini", std::ios::in);

	if(!configFile.is_open()){
		//This will happen if we can't read the file
		Debug::LogError("Could not open config.ini file for reading! Configuration changes will not loaded!", __FILE__, __LINE__);
		return;
	}

	std::string line;
	while(std::getline(configFile, line)){
		//Use '=' as a delimeter to get the key and the value from this line
		std::string key = line.substr(0, line.find('='));
		std::string value = line.substr(line.find('=') + 1, line.back());

		//If we find the key in ints then convert the value we found to an int and set it
		if(ints.find(key) != ints.end()){
			ints.find(key)->second.value = stoi(value);
		}

		//If we find the key in bools then convert the value we found to an int and set it
		if(bools.find(key) != bools.end()){
			bools.find(key)->second.value = stoi(value);
		}

		//If we find the key in floats then convert the value we found to an int and set it
		if(floats.find(key) != floats.end()){
			floats.find(key)->second.value = stof(value);
		}
	}

	//Close the file when we're done
	configFile.close();
}

void Config::WriteINI(){
	//Open the file for writing
	std::fstream configFile;
	configFile.open("config.ini", std::ios::out);

	if(!configFile.is_open()){
		//This will happen if we can't open the INI file
		Debug::LogError("Could not open config.ini for writing!", __FILE__, __LINE__);
		return;
	}

	for(auto const& i : ints){
		configFile << i.first << '=' << i.second.value << std::endl;
	}

	for(auto const& b : bools){
		configFile << b.first << '=' << b.second.value << std::endl;
	}

	for(auto const& f : floats){
		configFile << f.first << '=' << f.second.value << std::endl;
	}

	configFile.close();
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