#include "AudioManager.h"

#include <iostream>

#include "../Core/SceneManager.h"
#include "../Tools/Debug.h"

#include "AudioSource.h"
#include "AudioListener.h"

using namespace Vault;

FMOD::Studio::System* AudioManager::studioSystem = nullptr;
FMOD::System* AudioManager::system = nullptr;

bool AudioManager::Initialize(){
	FMOD_RESULT result = FMOD_OK;

	//Create the FMOD Studio System and check if the operation was successful
	result = FMOD::Studio::System::create(&studioSystem);
	if(result != FMOD_OK){
		Debug::LogError("FMOD Studio System could not be created! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
		return false;
	}

	result = studioSystem->getLowLevelSystem(&system);
	if(result != FMOD_OK){
		Debug::LogError("Could not get the Low Level System! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
		return false;
	}

	unsigned int version;
	result = system->getVersion(&version);
	if(result != FMOD_OK){
		Debug::LogError("FMOD Studio System version could not be found! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
		return false;
	}

	if(version != FMOD_VERSION){
		Debug::LogError("FMOD library version (" + std::to_string(version) + ") does not match header version (" + std::to_string(FMOD_VERSION) + ")!");
		return false;
	}

	//You can use this to customize advanced settings
	//system->setAdvancedSettings(FMOD_STUDIO_ADVANCEDSETTINGS);

	//Initialize the FMOD studio system and check if the operation was successful
	result = studioSystem->initialize(1024, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, 0);
	if(result != FMOD_OK){
		Debug::LogError("FMOD Studio System could not be initialized! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
		return false;
	}

	//Set the maximum number of audible voices
	//system->setSoftwareChannels(64);

	return true;
}

void AudioManager::Destroy(){
	FMOD_RESULT result = FMOD_OK;

	if(studioSystem != nullptr){
		result = studioSystem->release();
		if(result != FMOD_OK){
			Debug::LogError("FMOD Studio System was not released! FMOD Error Code: " + std::to_string(result));
			std::cout << "FMOD Error: " << result << std::endl;
		}

		studioSystem = nullptr;
		system = nullptr;
	}
}

void AudioManager::Update(){
	Scene* currentScene = SceneManager::CurrentScene();

	std::vector<AudioListener*> alList = std::vector<AudioListener*>(); //Temporary holder list
	std::vector<AudioListener*> audioListeners = std::vector<AudioListener*>();

	std::vector<AudioSource*> asList = std::vector<AudioSource*>(); //Temporary holder list
	std::vector<AudioSource*> audioSources = std::vector<AudioSource*>();

	//Find AudioListeners and AudioSources in the scene
	for(GameObject* go : currentScene->gameObjectList){
		alList = go->GetComponentsInFamily<AudioListener>();
		for(AudioListener* aL : alList){
			if(aL->GetEnable()){
				audioListeners.push_back(aL);
			}
		}

		asList = go->GetComponentsInFamily<AudioSource>();
		for(AudioSource* as : asList){
			if(as->GetEnable()){
				audioSources.push_back(as);
			}
		}
	}

	//Audio Listener(s) need to be updated every frame
	int i = 0;
	for(AudioListener* a : audioListeners){
		FMOD_VECTOR pos = a->Position();
		FMOD_VECTOR vel = a->Velocity();
		FMOD_VECTOR forw = a->Forward();
		FMOD_VECTOR up = a->Up();
		system->set3DListenerAttributes(i, &pos, &vel, &forw, &up);
		i++;
	}

	//Audio Sources that are looping also need to be updated every frame
	for(AudioSource* audioSource : audioSources){
		audioSource->Update();
	}

	//Update FMOD itself
	studioSystem->update();
	system->update(); //Not sure if this is needed
}

FMOD::Studio::System* AudioManager::StudioSystem(){
	return studioSystem;
}

FMOD::System* AudioManager::System(){
	return system;
}