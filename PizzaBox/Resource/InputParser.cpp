#include "InputParser.h"

#include <map>

#include "../Core/FileSystem.h"
#include "../Input/InputManager.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

bool InputParser::ParseInputBinds() {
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
			Debug::LogError("Could not parse Input bound keys! " + entry.first + " type not registered", __FILE__, __LINE__);
			return false;
		}
	}
	return true;
}

bool InputParser::ParseButtonInput(std::string entry, std::string name) {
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

bool InputParser::ParseAxisInput(std::string entry, std::string name) {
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