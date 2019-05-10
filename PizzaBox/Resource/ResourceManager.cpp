#include "ResourceManager.h"

#include <iostream>

#include "ResourceParser.h"

using namespace PizzaBox;

ResourceManager* ResourceManager::instance = nullptr;

ResourceManager::ResourceManager(){
	auto engine = ResourceParser::ParseEngineResources();
	auto game = ResourceParser::ParseGameResources();

	for(const auto res : engine.resources){
		std::string name;
		std::transform(res.first.begin(), res.first.end(), std::back_inserter(name), tolower);

		ResourceProfile* r = new ResourceProfile(res.second, false);
		resources.insert(std::make_pair(name, r));
	}

	for(const auto res : engine.permanentResources){
		std::string name;
		std::transform(res.first.begin(), res.first.end(), std::back_inserter(name), tolower);

		ResourceProfile* r = new ResourceProfile(res.second, true);
		resources.insert(std::make_pair(name, r));
	}

	for(const auto res : game.resources){
		std::string name;
		std::transform(res.first.begin(), res.first.end(), std::back_inserter(name), tolower);

		ResourceProfile* r = new ResourceProfile(res.second, false);
		resources.insert(std::make_pair(name, r));
	}

	for(const auto res : game.permanentResources){
		std::string name;
		std::transform(res.first.begin(), res.first.end(), std::back_inserter(name), tolower);

		ResourceProfile* r = new ResourceProfile(res.second, true);
		resources.insert(std::make_pair(name, r));
	}
}

ResourceManager::~ResourceManager(){
	for(auto i = resources.begin(); i != resources.end(); i++){
		delete i->second;
		i->second = nullptr;
	}

	resources.clear();
}

void ResourceManager::Initialize(){
	_ASSERT(instance == nullptr); //ResourceManager must not exist
	instance = new ResourceManager();
}

void ResourceManager::Destroy(){
	if(instance != nullptr){
		delete instance;
		instance = nullptr;
	}
}

void ResourceManager::AddResource(const std::string& resourceName_, Resource* resource_){
	_ASSERT(instance != nullptr); //ResourceManger must exist

	//We'll use a lower case version of the name so that creating resources is always case-insensitive
	std::string name;
	std::transform(resourceName_.begin(), resourceName_.end(), std::back_inserter(name), tolower);

	if(instance->resources.find(name) != instance->resources.end()){
		Debug::LogWarning("Resource with name [" + resourceName_ + "] already exists in ResourceManager!");
		return;
	}

	ResourceProfile* r = new ResourceProfile(resource_, false);
	instance->resources.insert(std::make_pair(name, r));
}

void ResourceManager::AddPermanentResource(const std::string& resourceName_, Resource* resource_){
	_ASSERT(instance != nullptr); //ResourceManger must exist

	//We'll use a lower case version of the name so that creating resources is always case-insensitive
	std::string name;
	std::transform(resourceName_.begin(), resourceName_.end(), std::back_inserter(name), tolower);

	//This assertion will trigger if a resource with this name is already in the map
	if(instance->resources.find(name) != instance->resources.end()){
		Debug::LogWarning("Resource with name [" + resourceName_ + "] already exists in ResourceManager!");
		return;
	}

	if(instance->resources.find(name) == instance->resources.end()){
		//If there isn't a resource with this name in the map then create one
		ResourceProfile* r = new ResourceProfile(resource_, true);
		instance->resources.insert(std::make_pair(name, r));
	}
}

void ResourceManager::UnloadResource(const std::string& resourceName_){
	_ASSERT(instance != nullptr); //ResourceManger must exist

	//We'll use a lower case version of the name so that unloading resources is always case-insensitive
	std::string name;
	std::transform(resourceName_.begin(), resourceName_.end(), std::back_inserter(name), tolower);

	//This assertion will trigger if the resource name is invalid
	_ASSERT(instance->resources.find(name) != instance->resources.end());
	
	if(instance->resources[name]->loadCount > 0){
		instance->resources[name]->loadCount--;
	}

	if(instance->resources[name]->loadCount == 0 && instance->resources[name]->isPermanent == false){
		//If this resource isn't being used anywhere and isn't a permanent resource then we unload it
		instance->resources[name]->resourcePtr->Unload();
	}
}

void ResourceManager::LoadPermanentResources(){
	_ASSERT(instance != nullptr); //ResourceManger must exist

	for(const auto& r : instance->resources){
		if(!r.second->isPermanent){
			continue;
		}

		LoadResource<Resource>(r.first);
	}
}

void ResourceManager::UnloadPermanentResources(){
	_ASSERT(instance != nullptr); //ResourceManger must exist

	for(const auto& r : instance->resources){
		if(!r.second->isPermanent){
			continue;
		}

		while(r.second->loadCount > 0){
			UnloadResource(r.first);
		}

		r.second->resourcePtr->Unload();
	}
}