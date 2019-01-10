#include "ResourceManager.h"

#include <iostream>

#include "ResourceParser.h"

using namespace PizzaBox;

//Initialize Static Variables Here
std::map<const std::string, ResourceProfile*> ResourceManager::resources = std::map<const std::string, ResourceProfile*>();

bool ResourceManager::Initialize(){
	if(ResourceParser::ParseEngineResources() == false){
		Debug::LogError("Could not parse engine resources!", __FILE__, __LINE__);
		return false;
	}

	if(ResourceParser::ParseGameResources() == false){
		Debug::LogError("Could not parse game resources!", __FILE__, __LINE__);
		return false;
	} 

	return true;
}

void ResourceManager::Destroy(){
	for(auto i = resources.begin(); i != resources.end(); i++){
		delete i->second;
		i->second = nullptr;
	}

	resources.clear();
}

void ResourceManager::AddResource(const std::string resourceName_, Resource* resource_){
	//This assertion will trigger if a resource with this name is already in the map
	_ASSERT(resources.find(resourceName_) == resources.end());

	if(resources.find(resourceName_) == resources.end()){
		//If there isn't a resource with this name in the map then create one
		ResourceProfile* r = new ResourceProfile(resource_, false);
		resources.insert(std::make_pair(resourceName_, r));
	}
}

void ResourceManager::AddPermanentResource(const std::string resourceName_,Resource* resource_){
	//This assertion will trigger if a resource with this name is already in the map
	_ASSERT(resources.find(resourceName_) == resources.end());

	if(resources.find(resourceName_) == resources.end()){
		//If there isn't a resource with this name in the map then create one
		ResourceProfile* r = new ResourceProfile(resource_, true);
		resources.insert(std::make_pair(resourceName_, r));
	}
}

void ResourceManager::UnloadResource(const std::string resourceName_){
	//This assertion will trigger if the resource name is invalid
	_ASSERT(resources.find(resourceName_) != resources.end());
	
	if(resources[resourceName_]->loadCount > 0){
		resources[resourceName_]->loadCount--;
	}

	if(resources[resourceName_]->loadCount == 0 && resources[resourceName_]->isPermanent == false){
		//If this resource isn't being used anywhere and isn't a permanent resource then we unload it
		resources[resourceName_]->resourcePtr->Unload();
	}
}