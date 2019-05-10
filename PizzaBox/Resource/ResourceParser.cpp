#include "ResourceParser.h"

#include <map>

#include "ResourceManager.h"
#include "Animation/AnimModel.h"
#include "Animation/AnimClip.h"
#include "Audio/AudioResource.h"
#include "Core/FileSystem.h"
#include "Graphics/Shader.h"
#include "Graphics/Texture.h"
#include "Graphics/Models/Model.h"
#include "Graphics/Sky/SkyBoxResource.h"
#include "Graphics/Text/Font.h"
#include "Tools/LuaScript.h"
 
using namespace PizzaBox;

ParsedResources ResourceParser::ParseEngineResources(){
	ParsedResources parsed;

	std::map<std::string, std::map<std::string, std::string>> engineResources;
	FileSystem::ReadRecords("Resources/EngineResources.ini", engineResources);

	for(const auto& entry : engineResources){
		_ASSERT(parsed.resources.find(entry.first) == parsed.resources.end());
		_ASSERT(parsed.permanentResources.find(entry.first) == parsed.permanentResources.end());

		if(entry.first == "Shaders"){
			for(const auto& resource : entry.second){
				parsed.resources[resource.first] = ParseShader(resource.second);
			}
		}else if(entry.first == "PermanentShaders"){
			for(const auto& resource : entry.second){
				parsed.permanentResources[resource.first] = ParseShader(resource.second);
			}
		}else{
			throw std::exception(("Could not parse engine resource of type [" + entry.first + "]").c_str());
		}
	}

	return parsed;
}

ParsedResources ResourceParser::ParseGameResources(){
	ParsedResources parsed;

	std::map<std::string, std::map<std::string, std::string>> gameResources;
	FileSystem::ReadRecords("Resources/GameResources.ini", gameResources);

	for(const auto& entry : gameResources){
		_ASSERT(parsed.resources.find(entry.first) == parsed.resources.end());
		_ASSERT(parsed.permanentResources.find(entry.first) == parsed.permanentResources.end());

		for(const auto& resource : entry.second){
			std::string filePath;
			auto pathStart = resource.second.find_first_of("\"") + 1;
			auto pathEnd = resource.second.find_last_of("\"") - 1;
			filePath = resource.second.substr(pathStart, pathEnd);

			if(entry.first == "Textures"){
				parsed.resources[resource.first] = new Texture(filePath);
			}else if(entry.first == "Skyboxes"){
				parsed.resources[resource.first] = new SkyBoxResource(filePath);
			}else if(entry.first == "Models"){
				parsed.resources[resource.first] = new Model(filePath);
			}else if(entry.first == "AnimModels"){
				parsed.resources[resource.first] = new AnimModel(filePath);
			}else if(entry.first == "AnimClips"){
				parsed.resources[resource.first] = new AnimClip(filePath);
			}else if(entry.first == "Fonts"){
				parsed.resources[resource.first] = new Font(filePath);
			}else if(entry.first == "Audio"){
				parsed.resources[resource.first] = new AudioResource(filePath);
			}else if(entry.first == "LuaScript"){
				parsed.resources[resource.first] = new LuaScript(filePath);
			}else if(entry.first == "Shaders"){
				parsed.resources[resource.first] = ParseShader(resource.second);
			}else if(entry.first == "PermanentTextures"){
				parsed.permanentResources[resource.first] = new Texture(filePath);
			}else if(entry.first == "PermanentSkyboxes"){
				parsed.permanentResources[resource.first] = new SkyBoxResource(filePath);
			}else if(entry.first == "PermanentModels"){
				parsed.permanentResources[resource.first] = new Model(filePath);
			}else if(entry.first == "PermanentAnimModels"){
				parsed.permanentResources[resource.first] = new AnimModel(filePath);
			}else if(entry.first == "PermanentAnimClips"){
				parsed.permanentResources[resource.first] = new AnimClip(filePath);
			}else if(entry.first == "PermanentFonts"){
				parsed.permanentResources[resource.first] = new Font(filePath);
			}else if(entry.first == "PermanentAudio"){
				parsed.permanentResources[resource.first] = new AudioResource(filePath);
			}else if(entry.first == "PermanentLuaScripts"){
				parsed.permanentResources[resource.first] = new LuaScript(filePath);
			}else if(entry.first == "PermanentShaders"){
				parsed.permanentResources[resource.first] = ParseShader(resource.second);
			}else{
				throw std::exception(("Could not parse game resource of type [" + entry.first + "]").c_str());
			}
		}
	}

	return parsed;
}
 
Shader* ResourceParser::ParseShader(const std::string& entry_){
	auto entryStart = entry_.find_first_of("(");

	#ifdef _DEBUG
	if(entryStart == -1){
		throw std::exception("Could not find expected symbol in Shader resource value!");
	}
	#endif //_DEBUG

	auto entryEnd = entry_.find_last_of(")");

	#ifdef _DEBUG
	if(entryEnd == -1){
		throw std::exception("Could not find expected symbol in Shader resource value!");
	}
	#endif //_DEBUG

	std::string fullEntry = entry_.substr(entryStart + 1, entryEnd - entryStart);

	auto vertStart = fullEntry.find_first_of("=", entryStart + 1);

	#ifdef _DEBUG
	if(vertStart == -1){
		throw std::exception("Could not find expected symbol in Shader resource value!");
	}
	#endif //_DEBUG

	auto vertEnd = fullEntry.find_first_of(",", vertStart + 1);
	#ifdef _DEBUG
	if(vertEnd == -1){
		throw std::exception("Could not find expected symbol in Shader resource value!");
	}
	#endif //_DEBUG

	std::string vertPath = fullEntry.substr(vertStart + 2, vertEnd - vertStart - 3);

	auto fragStart = fullEntry.find_first_of("=", vertEnd + 1);
	#ifdef _DEBUG
	if(fragStart == -1){
		throw std::exception("Could not find expected symbol in Shader resource value!");
	}
	#endif //_DEBUG

	auto fragEnd = fullEntry.find_first_of(",", fragStart + 1);
	bool fragIsEnd = false;
	if(fragEnd == -1){
		//If we don't find a comma after the fragPath, assume the frag path is the very end of the entry
		fragEnd = fullEntry.find_first_of(")", fragStart + 1);
		fragIsEnd = true;
		
		#ifdef _DEBUG
		if(fragEnd == -1){
			throw std::exception("Could not find expected symbol in Shader resource value!");
		}
		#endif //_DEBUG
	}

	std::string fragPath = fullEntry.substr(fragStart + 2, fragEnd - fragStart - 3);
	if(fragIsEnd){
		return new Shader(vertPath, fragPath);
	}

	auto argsStart = fullEntry.find_first_of("=", fragEnd + 1);
	#ifdef _DEBUG
	if(argsStart == -1){
		throw std::exception("Could not find expected symbol in Shader resource value!");
	}
	#endif //_DEBUG

	auto argsEnd = fullEntry.find_first_of(",", argsStart + 1);
	#ifdef _DEBUG
	if(argsEnd == -1){
		throw std::exception("Could not find expected symbol in Shader resource value!");
	}
	#endif //_DEBUG

	unsigned int argCount = stoi(fullEntry.substr(argsStart + 1, argsEnd - argsStart - 1));

	std::vector<std::string> args = std::vector<std::string>();
	auto start = argsStart;
	auto end = argsEnd;
	for(unsigned int i = 0; i < argCount; i++){
		start = fullEntry.find_first_of("=", end + 1);
		#ifdef _DEBUG
		if(start == -1){
			throw std::exception("Could not find expected symbol in Shader resource value!");
		}
		#endif //_DEBUG

		end = fullEntry.find_first_of(",", start + 1);
		if(end == -1){
			//We've hit the final argument? Search for a " and then cut that out
			end = fullEntry.find_last_of("\"");
			#ifdef _DEBUG
			if(end == -1){
				throw std::exception("Could not find expected symbol in Shader resource value!");
			}
			#endif //_DEBUG

			args.push_back(fullEntry.substr(start + 2, end - start - 2));
		}else{
			args.push_back(fullEntry.substr(start + 2, end - start - 2));
		}
	}

	if(args.size() != argCount){
		throw std::exception("An error has occured while parsing Shader resource!");
	}

	return new Shader(vertPath, fragPath, args);
}