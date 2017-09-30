#include "ResourceManager.h"

#include <iostream>

using namespace Vault;

ResourceManager* ResourceManager::instance = nullptr;

bool ResourceManager::Initialize(){
	if(instance != nullptr){
		std::cout << "Warning: InputManager has already been initialized! Ending function prematurely to avoid memory leak." << std::endl;
		return true;
	}

	instance = new ResourceManager();
	return true;
}

void ResourceManager::Destroy(){
	if(instance != nullptr){
		delete instance;
		instance = nullptr;
	}
}

//TODO
void ResourceManager::TextureLoader(){
}

//Initialize any member variables to default values
ResourceManager::ResourceManager(){
}

ResourceManager::~ResourceManager(){
}