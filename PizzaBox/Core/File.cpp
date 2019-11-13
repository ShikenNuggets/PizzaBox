#include "File.h"

#include "FileSystem.h"
#include "Tools/Debug.h"

using namespace PizzaBox;

File::File(const std::string& path_) : path(path_){
	_ASSERT(!path_.empty());
	future = std::async(FileSystem::ReadFile, path_);
	_ASSERT(future.valid());
}

std::vector<std::string> File::GetContents(){
	if(future.valid()){
		contents = future.get();
		if(contents.empty()){
			Debug::LogError("Could not read file [" + path + "]!");
		}
	}

	return contents;
}

std::map<std::string, std::map<std::string, std::string>> File::GetAsRecords(){
	auto var = GetContents();

	std::string currentSectionName = "";
	std::string line;

	std::map<std::string, std::map<std::string, std::string>> records;
	for(std::string line : contents){
		if(line.size() >= 1 && line.at(0) == '['){
			auto first = line.find('[') + 1;
			auto last = line.find_last_of(']');
			currentSectionName = line.substr(first, last - first);
			records.insert(std::make_pair(currentSectionName, std::map<std::string, std::string>()));
		}
		else if(line.size() >= 1){
			//Use '=' as a delimeter to get the key and the value from this line
			std::string key = line.substr(0, line.find('='));
			std::string value = line.substr(line.find('=') + 1);

			for(auto& val : records){
				if(val.first == currentSectionName){
					val.second.insert(std::make_pair(key, value));
				}
			}
		}
	}

	return records;
}

std::string File::ToString(){
	std::string result;
	std::vector<std::string> fileContents = GetContents();
	for(std::string s : fileContents){
		result += s + "\n";
	}

	return result;
}