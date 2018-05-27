#include "ResourceParser.h"

#include <map>

#include "../Core/FileSystem.h"
#include "ResourceManager.h"
#include "../Graphics/Shader.h"
#include "../Graphics/Texture.h"
#include "../Graphics/Sky/SkyBoxResource.h"
#include "../Graphics/Model.h"
#include "../Graphics/Text/Font.h"
#include "../Audio/AudioResource.h"

using namespace PizzaBox;

bool ResourceParser::ParseEngineResources(){
	std::map<std::string, std::map<std::string, std::string>> gameResources;
	FileSystem::ReadRecords("Resources/EngineResources.ini", gameResources);

	for(const auto& entry : gameResources){
		auto argSearch = entry.second.find(entry.first + "Args");
		auto vertSearch = entry.second.find(entry.first + "Vert");
		auto fragSearch = entry.second.find(entry.first + "Frag");

		if(argSearch == entry.second.end() || vertSearch == entry.second.end() || fragSearch == entry.second.end()){
			Debug::LogError("Could not find necessary information for engine resource " + entry.first + "!");
			return false;
		}

		int args = stoi(argSearch->second);
		switch(args){
			case 0:
				ResourceManager::AddResource(entry.first, new Shader(vertSearch->second, fragSearch->second, args));
				break;
			case 1:
				ResourceManager::AddResource(entry.first, new Shader(vertSearch->second, fragSearch->second, args, 0, "vVertex"));
				break;
			case 2:
				ResourceManager::AddResource(entry.first, new Shader(vertSearch->second, fragSearch->second, args, 0, "vVertex", 1, "vNormal"));
				break;
			case 3:
				ResourceManager::AddResource(entry.first, new Shader(vertSearch->second, fragSearch->second, args, 0, "vVertex", 1, "vNormal", 2, "vTexture"));
				break;
			default:
				Debug::LogError("Invalid number of shader arguments in shader " + entry.first + "!");
				return false;
		}
	}

	return true;
}

bool ResourceParser::ParseGameResources(){
	std::map<std::string, std::map<std::string, std::string>> gameResources;
	FileSystem::ReadRecords("Resources/GameResources.ini", gameResources);

	for(const auto& entry : gameResources){
		for(const auto& resource : entry.second){
			if(entry.first == "Textures"){
				ResourceManager::AddResource(resource.first, new Texture(resource.second));
			}else if(entry.first == "Skyboxes"){
				ResourceManager::AddResource(resource.first, new SkyBoxResource(resource.second));
			}else if(entry.first == "Models"){
				ResourceManager::AddResource(resource.first, new Model(resource.second));
			}else if(entry.first == "Fonts"){
				ResourceManager::AddResource(resource.first, new Font(resource.second));
			}else if(entry.first == "Audio"){
				ResourceManager::AddResource(resource.first, new AudioResource(resource.second));
			}else{
				Debug::LogError("Could not parse game resource of type " + entry.first + "!");
				return false;
			}
		}
	}

	return true;
}