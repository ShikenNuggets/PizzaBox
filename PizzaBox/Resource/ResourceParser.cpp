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
#include "../Input/InputManager.h"

using namespace PizzaBox;

bool ResourceParser::ParseEngineResources(){
	std::map<std::string, std::map<std::string, std::string>> engineResources;
	FileSystem::ReadRecords("Resources/EngineResources.ini", engineResources);

	for(const auto& entry : engineResources){
		if(entry.first == "Shaders"){
			for(const auto& resource : entry.second){
				Shader* shader = ParseShader(resource.second);
				if(shader == nullptr){
					Debug::LogError("Could not parse resource " + resource.first);
					return false;
				}
				ResourceManager::AddResource(resource.first, shader);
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
			}else if(entry.first == "Shaders"){
				Shader* shader = ParseShader(resource.second);
				if(shader == nullptr){
					Debug::LogError("Could not parse resource " + resource.first);
					return false;
				}
				ResourceManager::AddResource(resource.first, shader);
			}else{
				Debug::LogError("Could not parse game resource of type " + entry.first + "!");
				return false;
			}
		}
	}

	return true;
}

bool ResourceParser::ParseInputBinds() {
	std::map<std::string, std::map<std::string, std::string>> inputBinds;
	FileSystem::ReadRecords("Resources/InputResources.ini", inputBinds);

	for (const auto& entry : inputBinds) {
		if (entry.first == "InputButton") {
			for (const auto& key : entry.second) {
				bool status = ParseButtonInput(key.second, key.first);
				if (status == false) {
					Debug::LogError("Could not bind button inputs " + key.first);
					return false;
				}
			}
		}
		else if (entry.first == "InputAxis") {
			for (const auto& key : entry.second) {
				bool status = ParseAxisInput(key.second, key.first);
				if (status == false) {
					Debug::LogError("Could not bind axis inputs " + key.first);
					return false;
				}
			}
		}
		else {
			Debug::LogError("Could not parse Input bound keys! " + entry.first + " type not registered",__FILE__,__LINE__);
			return false;
		}
	}
	return true;
}

Shader* ResourceParser::ParseShader(std::string entry){
	auto entryStart = entry.find_first_of("(");

	#ifdef _DEBUG
	if(entryStart == -1){
		Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
		return nullptr;
	}
	#endif //_DEBUG

	auto entryEnd = entry.find_last_of(")");

	#ifdef _DEBUG
	if(entryEnd == -1){
		Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
		return nullptr;
	}
	#endif //_DEBUG

	std::string fullEntry = entry.substr(entryStart + 1, entryEnd - entryStart);

	auto vertStart = fullEntry.find_first_of("=", entryStart + 1);

	#ifdef _DEBUG
	if(vertStart == -1){
		Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
		return nullptr;
	}
	#endif //_DEBUG

	auto vertEnd = fullEntry.find_first_of(",", vertStart + 1);
	#ifdef _DEBUG
	if(vertEnd == -1){
		Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
		return nullptr;
	}
	#endif //_DEBUG

	std::string vertPath = fullEntry.substr(vertStart + 2, vertEnd - vertStart - 3);

	auto fragStart = fullEntry.find_first_of("=", vertEnd + 1);
	#ifdef _DEBUG
	if(fragStart == -1){
		Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
		return nullptr;
	}
	#endif //_DEBUG

	auto fragEnd = fullEntry.find_first_of(",", fragStart + 1);
	#ifdef _DEBUG
	if(fragEnd == -1){
		Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
		return nullptr;
	}
	#endif //_DEBUG

	std::string fragPath = fullEntry.substr(fragStart + 2, fragEnd - fragStart - 3);

	auto argsStart = fullEntry.find_first_of("=", fragEnd + 1);
	#ifdef _DEBUG
	if(argsStart == -1){
		Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
		return nullptr;
	}
	#endif //_DEBUG

	auto argsEnd = fullEntry.find_first_of(",", argsStart + 1);
	#ifdef _DEBUG
	if(argsEnd == -1){
		Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
		return nullptr;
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
			Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
			return nullptr;
		}
		#endif //_DEBUG

		end = fullEntry.find_first_of(",", start + 1);
		if(end == -1){
			//We've hit the final argument? Search for a " and then cut that out
			end = fullEntry.find_last_of("\"");
			#ifdef _DEBUG
			if(end == -1){
				Debug::LogError("Could not find expected symbol in Shader resource value!", __FILE__, __LINE__);
				return nullptr;
			}
			#endif //_DEBUG

			args.push_back(fullEntry.substr(start + 2, end - start - 2));
		}else{
			args.push_back(fullEntry.substr(start + 2, end - start - 2));
		}
	}

	if(args.size() != argCount){
		Debug::LogError("An error occured while parsing Shader resource!");
		return nullptr;
	}

	return new Shader(vertPath, fragPath, args);
}

bool ResourceParser::ParseButtonInput(std::string entry, std::string name) {
	auto entryStart = entry.find_first_of("("); 
	#ifdef _DEBUG
	if (entryStart == -1) {
		Debug::LogError("Could not find expected symbol in Input binds!", __FILE__, __LINE__);
		return false;
	}
	#endif //_DEBUG

	auto entryEnd = entry.find_last_of(")"); 
	#ifdef _DEBUG
	if (entryEnd == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
	#endif //_DEBUG

	std::string fullEntry = entry.substr(entryStart + 1, entryEnd - entryStart);
	//------------Handles Key------------------------------------
	auto keyStart = fullEntry.find_first_of("=", entryStart + 1);
	#ifdef _DEBUG
	if (keyStart == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
	#endif //_DEBUG

	auto keyEnd = fullEntry.find_first_of(",", keyStart + 1);
	#ifdef _DEBUG
	if (keyEnd == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
	#endif //_DEBUG

	std::string key = fullEntry.substr(keyStart + 2, keyEnd - keyStart - 3);
	//------------Handles Key------------------------------------
	//------------Handles Gamepad X------------------------------
	auto gamePadXStart = fullEntry.find_first_of("=", keyEnd + 1);
	#ifdef _DEBUG
	if (gamePadXStart == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
	#endif //_DEBUG

	auto gamePadXEnd = fullEntry.find_first_of(",", gamePadXStart + 1);
	#ifdef _DEBUG
	if (gamePadXEnd == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
	#endif //_DEBUG

	unsigned int GamePadX = stoi(fullEntry.substr(gamePadXStart + 1, gamePadXEnd - gamePadXStart - 1));
	//------------Handles Gamepad X------------------------------
	//------------Handles Gamepad Y------------------------------
	auto gamePadYStart = fullEntry.find_first_of("=", gamePadXEnd + 1);
	#ifdef _DEBUG
	if (gamePadYStart == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
	#endif //_DEBUG

	auto gamePadYEnd = fullEntry.find_first_of(",", gamePadYStart + 1);
	#ifdef _DEBUG
	if (gamePadXEnd == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
	#endif //_DEBUG

	unsigned int GamePadY = stoi(fullEntry.substr(gamePadYStart + 1, gamePadYEnd - gamePadYStart - 1));
	//------------Handles Gamepad Y------------------------------
	//Creates Button
	Button* button = new Button();
	SDL_Keycode keycode = SDL_GetKeyFromName(key.c_str()); 
	button->SetKeyInput(keycode);
	button->SetGamepadInput(GamePadX, GamePadY);
	InputManager::AddButton(name, button);
	 
	return true;
}

bool ResourceParser::ParseAxisInput(std::string entry, std::string name) {
	auto entryStart = entry.find_first_of("(");
#ifdef _DEBUG
	if (entryStart == -1) {
		Debug::LogError("Could not find expected symbol in Input binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	auto entryEnd = entry.find_last_of(")");
#ifdef _DEBUG
	if (entryEnd == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	std::string fullEntry = entry.substr(entryStart + 1, entryEnd - entryStart);
	//------------Handles Key1------------------------------------
	auto key1Start = fullEntry.find_first_of("=", entryStart + 1);
#ifdef _DEBUG
	if (key1Start == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	auto key1End = fullEntry.find_first_of(",", key1Start + 1);
#ifdef _DEBUG
	if (key1End == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	std::string key1 = fullEntry.substr(key1Start + 2, key1End - key1Start - 3);
	//------------Handles Key1------------------------------------
	//------------Handles Key2------------------------------------
	auto key2Start = fullEntry.find_first_of("=", key1Start + 1);
#ifdef _DEBUG
	if (key2Start == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	auto key2End = fullEntry.find_first_of(",", key2Start + 1);
#ifdef _DEBUG
	if (key2End == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	std::string key2 = fullEntry.substr(key2Start + 2, key2End - key2Start - 3);
	//------------Handles Key2------------------------------------
	//------------Handles Gamepad X------------------------------
	auto gamePadXStart = fullEntry.find_first_of("=", key2End + 1);
#ifdef _DEBUG
	if (gamePadXStart == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	auto gamePadXEnd = fullEntry.find_first_of(",", gamePadXStart + 1);
#ifdef _DEBUG
	if (gamePadXEnd == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	unsigned int GamePadX = stoi(fullEntry.substr(gamePadXStart + 1, gamePadXEnd - gamePadXStart - 1));
	//------------Handles Gamepad X------------------------------
	//------------Handles Gamepad Y------------------------------
	auto gamePadYStart = fullEntry.find_first_of("=", gamePadXEnd + 1);
#ifdef _DEBUG
	if (gamePadYStart == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	auto gamePadYEnd = fullEntry.find_first_of(",", gamePadYStart + 1);
#ifdef _DEBUG
	if (gamePadXEnd == -1) {
		Debug::LogError("Could not find expected symbol in Input Binds!", __FILE__, __LINE__);
		return false;
	}
#endif //_DEBUG

	unsigned int GamePadY = stoi(fullEntry.substr(gamePadYStart + 1, gamePadYEnd - gamePadYStart - 1));
	//------------Handles Gamepad Y------------------------------
	//Creates Button
	Axis* axis = new Axis();
	SDL_Keycode keycode1 = SDL_GetKeyFromName(key1.c_str());
	SDL_Keycode keycode2 = SDL_GetKeyFromName(key2.c_str()); 
	axis->SetKeyInput(keycode1, keycode2);
	axis->SetGamepadAxis(GamePadX, GamePadY);
	InputManager::AddAxis(name, axis);

	return true;
}
 