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
			filestream.open(file_, std::ios::out, std::ios::app);
			break;
		case PizzaBox::FileSystem::WriteType::clear:
			filestream.open(file_, std::ios::out, std::ios::trunc);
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