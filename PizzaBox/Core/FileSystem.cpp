#include "FileSystem.h"

#include <fstream>

#include "../Tools/Debug.h"

using namespace PizzaBox;

bool FileSystem::Initialize(){
	return true;
}

void FileSystem::Destroy(){
}

std::vector<std::string> FileSystem::ReadFile(std::string file_){
	std::vector<std::string> fileContents;

	std::fstream filestream;
	filestream.open(file_, std::ios::in);

	if(!filestream.is_open()){
		Debug::LogError("Could not open " + file_ + " for reading!", __FILE__, __LINE__);
		return fileContents;
	}

	std::string line;
	while(std::getline(filestream, line)){
		fileContents.push_back(line);
	}

	//Close the file when we're done
	filestream.close();
	return fileContents;
}

void FileSystem::WriteToFile(std::string file_, std::string content_, WriteType type_){
	std::fstream filestream;

	switch(type_){
		case PizzaBox::FileSystem::WriteType::append:
			filestream.open(file_, std::ios::out | std::ios_base::app);
			break;
		case PizzaBox::FileSystem::WriteType::clear:
			filestream.open(file_, std::ios::out | std::ios_base::trunc);
			break;
		case PizzaBox::FileSystem::WriteType::overwrite:
			filestream.open(file_, std::ios::out);
			break;
		default:
			break;
	}

	if(!filestream.is_open()){
		Debug::LogError("Could not open " + file_ + " for writing!", __FILE__, __LINE__);
		return;
	}

	filestream << content_;
	filestream.close();
}

std::map<std::string, std::string> FileSystem::ReadRecords(std::string file_){
	std::map<std::string, std::string> records;

	std::fstream filestream;
	filestream.open(file_, std::ios::in);

	if(!filestream.is_open()){
		Debug::LogError("Could not open " + file_ + " for writing!", __FILE__, __LINE__);
		return records;
	}

	std::string line;
	while(std::getline(filestream, line)){
		//Use '=' as a delimeter to get the key and the value from this line
		std::string key = line.substr(0, line.find('='));
		std::string value = line.substr(line.find('=') + 1, line.back());
		records.insert(std::make_pair(key, value));
	}

	return records;
}

void FileSystem::WriteRecords(std::string file_, std::map<std::string, std::string> records_, WriteType type_){
	std::fstream filestream;

	switch(type_){
		case PizzaBox::FileSystem::WriteType::append:
			filestream.open(file_, std::ios::out | std::ios::app);
			break;
		case PizzaBox::FileSystem::WriteType::clear:
			filestream.open(file_, std::ios::out | std::ios::trunc);
			break;
		case PizzaBox::FileSystem::WriteType::overwrite:
			filestream.open(file_, std::ios::out);
			break;
		default:
			break;
	}

	if(!filestream.is_open()){
		Debug::LogError("Could not open " + file_ + " for writing!", __FILE__, __LINE__);
		return;
	}

	for(const auto& value : records_){
		filestream << value.first << "=" << value.second << std::endl;
	}

	filestream.close();
}