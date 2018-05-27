#include "Config.h"

#include <iostream>
#include <fstream>
#include <algorithm>

#include "../Tools/Debug.h"
#include "FileSystem.h"

using namespace PizzaBox;

std::vector<ConfigFile> Config::files = std::vector<ConfigFile>();

bool Config::Initialize(){
	//Create all necessary config options and set default values for them
	SetDefaults();

	for(ConfigFile& file : files){
		std::fstream configFile;
		configFile.open(file.fileName, std::ios::in || std::ios::out);

		if(configFile.is_open()){
			//If the file was opened succesfully then we know that the file exists
			configFile.close();
			//Read the settings from the INI file
			ReadINI(file.fileName);
			//Rewrite the INI file just in case
			WriteINI(file.fileName);
		}else{
			configFile.close();
			//If the file doesn't exist then rewrite it
			WriteINI(file.fileName);
		}
	}

	return true;
}

void Config::Destroy(){
	files.clear();
}

void Config::SetDefaults(){
	CreateConfigFile("UserConfig.ini");

	AddConfig("UserConfig.ini", "WindowX", 800);
	AddConfig("UserConfig.ini", "WindowY", 600);
	AddConfig("UserConfig.ini", "Fullscreen", false);
	AddConfig("UserConfig.ini", "TargetFPS", 60);
}

void Config::ReadINI(std::string file_){
	ConfigFile* file = nullptr;

	for(ConfigFile& cf : files){
		if(cf.fileName == file_){
			file = &cf;
			break;
		}
	}

	_ASSERT(file != nullptr);

	std::map<std::string, std::string> records;
	FileSystem::ReadRecords(file_, records);

	for(const auto& value : records){
		//If we find the key in ints then convert the value we found to an int and set it
		if(file->ints.find(value.first) != file->ints.end()){
			file->ints.find(value.first)->second = stoi(value.second);
		}

		//If we find the key in bools then convert the value we found to an int and set it
		if(file->bools.find(value.first) != file->bools.end()){
			file->bools.find(value.first)->second = stoi(value.second);
		}

		//If we find the key in floats then convert the value we found to an int and set it
		if(file->floats.find(value.first) != file->floats.end()){
			file->floats.find(value.first)->second = stof(value.second);
		}

		//If we find the key in strings then set it
		if(file->strings.find(value.first) != file->strings.end()){
			file->strings.find(value.first)->second = value.second;
		}
	}
}

void Config::WriteINI(std::string file_){
	for(ConfigFile& file : files){
		std::map<std::string, std::string> records;

		for(auto const& i : file.ints){
			records.insert(std::make_pair(i.first, std::to_string(i.second)));
		}

		for(auto const& b : file.bools){
			records.insert(std::make_pair(b.first, std::to_string(b.second)));
		}

		for(auto const& f : file.floats){
			records.insert(std::make_pair(f.first, std::to_string(f.second)));
		}

		for(auto const& s : file.strings){
			records.insert(std::make_pair(s.first, s.second));
		}

		FileSystem::WriteRecords(file.fileName, records, FileSystem::WriteType::clear);
	}
}

int Config::GetInt(std::string config_){
	//Converts the key to lowercase so that searching is not case sensitive
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);

	for(ConfigFile& file : files){
		auto search = file.ints.find(config_);
		if(search != file.ints.end()){
			return search->second;
		}
	}

	//This will happen if you search for a key that doesn't exist
	Debug::LogError("Attempted to access a config setting that doesn't exist!", __FILE__, __LINE__);
	return 0;
}

bool Config::GetBool(std::string config_){
	//Converts the key to lowercase so that searching is not case sensitive
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);

	for(ConfigFile& file : files){
		auto search = file.bools.find(config_);
		if(search != file.bools.end()){
			return search->second;
		}
	}

	//This will happen if you search for a key that doesn't exist
	Debug::LogError("Attempted to access a config setting that doesn't exist!", __FILE__, __LINE__);
	return false;
}

float Config::GetFloat(std::string config_){
	//Converts the key to lowercase so that searching is not case sensitive
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);

	for(ConfigFile& file : files){
		auto search = file.floats.find(config_);
		if(search != file.floats.end()){
			return search->second;
		}
	}

	//This will happen if you search for a key that doesn't exist
	Debug::LogError("Attempted to access a config setting that doesn't exist!", __FILE__, __LINE__);
	return 0.0f;
}

std::string Config::GetString(std::string config_){
	//Converts the key to lowercase so that searching is not case sensitive
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);

	for(ConfigFile& file : files){
		auto search = file.strings.find(config_);
		if(search != file.strings.end()){
			return search->second;
		}
	}

	//This will happen if you search for a key that doesn't exist
	Debug::LogError("Attempted to access a config setting that doesn't exist!", __FILE__, __LINE__);
	return "";
}

void Config::SetInt(std::string config_, int value_){
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);

	for(ConfigFile& file : files){
		auto search = file.ints.find(config_);
		if(search != file.ints.end()){
			search->second = value_;
			WriteINI(file.fileName);
			return;
		}
	}

	//This will happen if you search for a key that doesn't exist
	Debug::LogError("Attempted to set a config setting that doesn't exist!", __FILE__, __LINE__);
}

void Config::SetBool(std::string config_, bool value_){
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);

	for(ConfigFile& file : files){
		auto search = file.bools.find(config_);
		if(search != file.bools.end()){
			search->second = value_;
			WriteINI(file.fileName);
			return;
		}
	}

	//This will happen if you search for a key that doesn't exist
	Debug::LogError("Attempted to set a config setting that doesn't exist!", __FILE__, __LINE__);
}

void Config::SetFloat(std::string config_, float value_){
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);

	for(ConfigFile& file : files){
		auto search = file.floats.find(config_);
		if(search != file.floats.end()){
			search->second = value_;
			WriteINI(file.fileName);
			return;
		}
	}

	//This will happen if you search for a key that doesn't exist
	Debug::LogError("Attempted to set a config setting that doesn't exist!", __FILE__, __LINE__);
}

void Config::SetString(std::string config_, std::string value_){
	std::transform(config_.begin(), config_.end(), config_.begin(), ::tolower);

	for(ConfigFile& file : files){
		auto search = file.strings.find(config_);
		if(search != file.strings.end()){
			search->second = value_;
			WriteINI(file.fileName);
			return;
		}
	}

	//This will happen if you search for a key that doesn't exist
	Debug::LogError("Attempted to set a config setting that doesn't exist!", __FILE__, __LINE__);
}

void Config::CreateConfigFile(std::string file_){
	files.push_back(ConfigFile(file_));
}

void Config::AddConfig(std::string file_, std::string key_, int value_){
	for(ConfigFile& file : files){
		if(file.fileName == file_){
			std::transform(key_.begin(), key_.end(), key_.begin(), ::tolower);
			file.ints.emplace(key_, value_);
		}
	}
}

void Config::AddConfig(std::string file_, std::string key_, bool value_){
	for(ConfigFile& file : files){
		if(file.fileName == file_){
			std::transform(key_.begin(), key_.end(), key_.begin(), ::tolower);
			file.bools.emplace(key_, value_);
		}
	}
}

void Config::AddConfig(std::string file_, std::string key_, float value_){
	for(ConfigFile& file : files){
		if(file.fileName == file_){
			std::transform(key_.begin(), key_.end(), key_.begin(), ::tolower);
			file.floats.emplace(key_, value_);
		}
	}
}

void Config::AddConfig(std::string file_, std::string key_, std::string value_){
	for(ConfigFile& file : files){
		if(file.fileName == file_){
			std::transform(key_.begin(), key_.end(), key_.begin(), ::tolower);
			file.strings.emplace(key_, value_);
		}
	}
}