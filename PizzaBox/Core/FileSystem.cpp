#include "FileSystem.h"

#include <algorithm>
#include <fstream>
#include <mutex>

#include "Tools/Debug.h"

using namespace PizzaBox;

std::mutex lockedFilesMutex;
bool FileSystem::initialized = false;
std::vector<std::string> FileSystem::lockedFiles;

#define DP_MAX_ITERATIONS 1'000'000
#define DEADLOCK_PREVENTION(condition) int count = 0; while(condition){ count++; if(count > DP_MAX_ITERATIONS){_ASSERT(false);} }

bool FileSystem::Initialize(){
	initialized = true;
	return true;
}

void FileSystem::Destroy(){
	initialized = false;
}

bool FileSystem::FileExists(std::string file_){
	DEADLOCK_PREVENTION(IsLocked(file_))
	//while(IsLocked(file_)){ /* TODO - Deadlock Detection */ }
	Lock(file_);

	std::fstream filestream;
	filestream.open(file_, std::ios::in);

	if(filestream.is_open()){
		Unlock(file_);
		return true;
	}

	Unlock(file_);
	return false;
}

std::vector<std::string> FileSystem::ReadFile(std::string file_){
	DEADLOCK_PREVENTION(IsLocked(file_))
	Lock(file_);

	std::vector<std::string> fileContents;

	std::fstream filestream;
	filestream.open(file_, std::ios::in);

	if(!filestream.is_open()){
		Debug::LogError("Could not open " + file_ + " for reading!", __FILE__, __LINE__);
		Unlock(file_);
		return fileContents;
	}

	std::string line;
	while(std::getline(filestream, line)){
		fileContents.push_back(line);
	}

	//Close the file when we're done
	filestream.close();
	Unlock(file_);
	return fileContents;
}

//std::string FileSystem::ReadFileToString(std::string file_){
//	std::string result;
//	std::vector<std::string> fileContents = ReadFile(file_);
//	for(std::string s : fileContents){
//		result += s + "\n";
//	}
//
//	return result;
//}

void FileSystem::WriteToFile(std::string file_, std::string content_, WriteType type_){
	DEADLOCK_PREVENTION(IsLocked(file_))
	Lock(file_);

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
		Unlock(file_);
		return;
	}

	filestream << content_;
	filestream.close();
	Unlock(file_);
}

void FileSystem::ReadRecords(std::string file_, std::map<std::string, std::map<std::string, std::string>>& records_){
	DEADLOCK_PREVENTION(IsLocked(file_))
	Lock(file_);

	std::fstream filestream;
	filestream.open(file_, std::ios::in);

	if(!filestream.is_open()){
		Debug::LogError("Could not open " + file_ + " for reading!", __FILE__, __LINE__);
		return;
	}

	std::string currentSectionName = "";
	std::string line;
	while(std::getline(filestream, line)){
		if(line.size() >= 1 && line.at(0) == '['){
			auto first = line.find('[') + 1;
			auto last = line.find_last_of(']');
			currentSectionName = line.substr(first, last - first);
			records_.insert(std::make_pair(currentSectionName, std::map<std::string, std::string>()));
		}else if(line.size() >= 1){
			//Use '=' as a delimeter to get the key and the value from this line
			std::string key = line.substr(0, line.find('='));
			std::string value = line.substr(line.find('=') + 1);

			for(auto& val : records_){
				if(val.first == currentSectionName){
					val.second.insert(std::make_pair(key, value));
				}
			}
		}
	}

	Unlock(file_);
}

void FileSystem::WriteRecords(std::string file_, const std::map<std::string, std::map<std::string, std::string>>& records_, WriteType type_){
	DEADLOCK_PREVENTION(IsLocked(file_))
	Lock(file_);
	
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
		Unlock(file_);
		return;
	}

	bool firstLine = true;
	for(const auto& value : records_){
		if(!firstLine){
			filestream << std::endl << std::endl;
		}else{
			firstLine = false;
		}

		filestream << "[" << value.first << "]";
		for(const auto& innerValue : value.second){
			filestream << std::endl << innerValue.first << "=" << innerValue.second;
		}
	}

	filestream.close();
	Unlock(file_);
}

bool FileSystem::IsLocked(const std::string& file_){
	while(!initialized){}
	std::lock_guard<std::mutex> guard(lockedFilesMutex);
	return std::find(lockedFiles.begin(), lockedFiles.end(), file_) != lockedFiles.end();
}

void FileSystem::Lock(const std::string& file_){
	if(IsLocked(file_)){
		Debug::LogWarning("Trying to lock a file that is already locked!");
		return;
	}

	std::lock_guard<std::mutex> guard(lockedFilesMutex);
	lockedFiles.push_back(file_);
}

void FileSystem::Unlock(const std::string& file_){
	if(!IsLocked(file_)){
		Debug::LogWarning("Trying to unlock a file that is already unlocked!");
		return;
	}

	std::lock_guard<std::mutex> guard(lockedFilesMutex);
	lockedFiles.erase(std::remove(lockedFiles.begin(), lockedFiles.end(), file_), lockedFiles.end());
}