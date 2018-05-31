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
	std::map<std::string, std::map<std::string, std::string>> engineResources;
	FileSystem::ReadRecords("Resources/EngineResources.ini", engineResources);

	for(const auto& entry : engineResources){
		if(entry.first == "Shaders"){
			for(const auto& resource : entry.second){
				auto entryStart = resource.second.find_first_of("(");
				auto entryEnd = resource.second.find_last_of(")");
				std::string fullEntry = resource.second.substr(entryStart + 1, entryEnd - entryStart);

				auto vertStart = fullEntry.find_first_of("=", entryStart + 1);
				auto vertEnd = fullEntry.find_first_of(",", vertStart + 1);
				std::string vertPath = fullEntry.substr(vertStart + 2, vertEnd - vertStart - 3);

				auto fragStart = fullEntry.find_first_of("=", vertEnd + 1);
				auto fragEnd = fullEntry.find_first_of(",", fragStart + 1);
				std::string fragPath = fullEntry.substr(fragStart + 2, fragEnd - fragStart - 3);

				auto argsStart = fullEntry.find_first_of("=", fragEnd + 1);
				auto argsEnd = fullEntry.find_first_of(",", argsStart + 1);
				unsigned int argCount = stoi(fullEntry.substr(argsStart + 1, argsEnd - argsStart - 1));

				std::vector<std::string> args = std::vector<std::string>();
				auto start = argsStart;
				auto end = argsEnd;
				for(unsigned int i = 0; i < argCount; i++){
					start = fullEntry.find_first_of("=", end + 1);
					end = fullEntry.find_first_of(",", start + 1);
					args.push_back(fullEntry.substr(start + 2, end - start - 3));
				}

				if(args.size() != argCount){
					Debug::LogError("An error occured while parsing resource " + resource.first);
					return false;
				}

				ResourceManager::AddResource(resource.first, new Shader(vertPath, fragPath, args));
			}
		}else{
			Debug::LogError("Could not parse engine resource of type " + entry.first + "!");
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
			std::string filePath;
			auto pathStart = resource.second.find_first_of("\"") + 1;
			auto pathEnd = resource.second.find_last_of("\"") - 1;
			filePath = resource.second.substr(pathStart, pathEnd);

			if(entry.first == "Textures"){
				ResourceManager::AddResource(resource.first, new Texture(filePath));
			}else if(entry.first == "Skyboxes"){
				ResourceManager::AddResource(resource.first, new SkyBoxResource(filePath));
			}else if(entry.first == "Models"){
				ResourceManager::AddResource(resource.first, new Model(filePath));
			}else if(entry.first == "Fonts"){
				ResourceManager::AddResource(resource.first, new Font(filePath));
			}else if(entry.first == "Audio"){
				ResourceManager::AddResource(resource.first, new AudioResource(filePath));
			}else{
				Debug::LogError("Could not parse game resource of type " + entry.first + "!");
				return false;
			}
		}
	}

	return true;
}