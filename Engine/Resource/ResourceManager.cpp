#include "ResourceManager.h"
#include "../Tools/Debug.h"
#include <iostream>

using namespace Vault;

//Initialize Static Variables Here
std::map<std::string, Profile> ResourceManager::resources = std::map<std::string, Profile>();

bool ResourceManager::Initialize(){
	return true;
}

void ResourceManager::Destroy(){ 
	resources.clear();
}

void ResourceManager::AddResource(std::string resourceName, Resource* egg) {
	//look through map for the key
	auto newRes = resources.find(resourceName);

	//check if its not in the map
	if (newRes == resources.end()) {
		Profile temp = Profile(egg, false);
		resources.insert(std::make_pair(resourceName, temp));
	}
	else {
		printf("What");
		//Debug::LogWarning(resourceName + " already exist");
	}
}
void ResourceManager::AddPermanentResource(std::string resourceName,Resource* egg) {
	//look through map for the key
	auto newRes = resources.find(resourceName);

	//check if its not in the map
	if (newRes == resources.end()) {
		Profile temp = Profile(egg, true);
		resources.insert(std::make_pair(resourceName, temp));
	} else {
		Debug::LogWarning(resourceName + " already exist");
	}
}
void ResourceManager::UnloadResource(std::string resourceName) {
	//look through map for the key
	auto unload = resources.find(resourceName);

	//check if its not in the map
	if (unload == resources.end()) {
		Debug::LogWarning(resourceName + " not in memory");
		return;
	}
	//if found
	if (unload->second.count != 0 ) {
		resources.at(resourceName).count--;
	}
	//if count is 0 and its not a permanent unload resource
	if (unload->second.count == 0 && unload->second.isPerm == false) {
		resources.at(resourceName).source->Unload();
	}
}