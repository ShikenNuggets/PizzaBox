#include "AudioManager.h"

#include <fmod_errors.h>

#include "AudioListener.h"
#include "AudioSource.h"
#include "../Core/SceneManager.h"
#include "../Tools/Debug.h"

using namespace Vault;

FMOD::Studio::System* AudioManager::studioSystem = nullptr;
FMOD::System* AudioManager::system = nullptr;

bool AudioManager::Initialize(){
	//Create the FMOD Studio System
	FMOD_RESULT result = FMOD::Studio::System::create(&studioSystem);
	if(result != FMOD_OK){
		Debug::LogError("FMOD Studio System could not be created! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		return false;
	}

	//Get the Low Level System from the Studio System
	result = studioSystem->getLowLevelSystem(&system);
	if(result != FMOD_OK){
		Debug::LogError("Could not get the Low Level System! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		return false;
	}

	//Get the version of FMOD from the library
	unsigned int version;
	result = system->getVersion(&version);
	if(result != FMOD_OK){
		Debug::LogError("FMOD Studio System version could not be found! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		return false;
	}

	//Check the header version number against the library version number
	//If they don't match, then the library is incompatible with the headers
	if(version != FMOD_VERSION){
		Debug::LogError("FMOD library version (" + std::to_string(version) + ") does not match header version (" + std::to_string(FMOD_VERSION) + ")!");
		return false;
	}

	//You can use this to customize advanced settings
	//system->setAdvancedSettings(FMOD_STUDIO_ADVANCEDSETTINGS);

	//Initialize the FMOD studio system (which also initialized the low level system)
	result = studioSystem->initialize(1024, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, 0);
	if(result != FMOD_OK){
		Debug::LogError("FMOD Studio System could not be initialized! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		return false;
	}

	//Set the maximum number of audible voices
	//system->setSoftwareChannels(64);

	return true;
}

void AudioManager::Destroy(){
	if(studioSystem != nullptr){
		FMOD_RESULT result = studioSystem->release();
		if(result != FMOD_OK){
			Debug::LogError("FMOD Studio System was not released! FMOD Error Code: " + std::string(FMOD_ErrorString(result)));
		}

		studioSystem = nullptr;
		system = nullptr;
	}
}

void AudioManager::Update(){
	std::vector<AudioListener*> alList = std::vector<AudioListener*>(); //Temporary holder list
	std::vector<AudioListener*> audioListeners = std::vector<AudioListener*>();

	std::vector<AudioSource*> asList = std::vector<AudioSource*>(); //Temporary holder list
	std::vector<AudioSource*> audioSources = std::vector<AudioSource*>();

	//Find AudioListeners and AudioSources in the scene
	for(GameObject* go : SceneManager::CurrentScene()->gameObjectList){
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