#include "AudioManager.h"

#include "../Core/SceneManager.h"

using namespace Vault;

FMOD::Studio::System* AudioManager::studioSystem = nullptr;
FMOD::System* AudioManager::system = nullptr;

bool AudioManager::Initialize(){
	FMOD_RESULT result;

	//Create the FMOD Studio System and check if the operation was successful
	result = FMOD::Studio::System::create(&studioSystem);
	if(result != FMOD_OK){
		std::cout << "Error: FMOD Studio System could not be created! FMOD ERROR: " << result << std::endl;
		return false;
	}

	result = studioSystem->getLowLevelSystem(&system);
	if(result != FMOD_OK){
		std::cout << "Error: Could not get the Low Level System! FMOD ERROR: " << result << std::endl;
		return false;
	}

	unsigned int version;
	result = system->getVersion(&version);
	if(result != FMOD_OK){
		std::cout << "Error: FMOD Studio System version could not be found! FMOD ERROR: " << result << std::endl;
		return false;
	}

	if(version < FMOD_VERSION){
		std::cout << "Error: FMOD lib version(" << version << ") dooes not match header version(" << FMOD_VERSION << ")!" << std::endl;
		return false;
	}

	//You can use this to customize advanced settings
	//system->setAdvancedSettings(FMOD_STUDIO_ADVANCEDSETTINGS);

	//Initialize the FMOD studio system and check if the operation was successful
	result = studioSystem->initialize(1024, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, 0);
	if(result != FMOD_OK){
		std::cout << "Error: FMOD Studio System could not be initialized! FMOD ERROR: " << result << std::endl;
		return false;
	}

	//Set the maximum number of audible voices
	//system->setSoftwareChannels(64);

	return true;
}

void AudioManager::Destroy(){
	FMOD_RESULT result;

	if(studioSystem != nullptr){
		result = studioSystem->release();
		if(result != FMOD_OK){
			std::cout << "Error: FMOD Studio System was not released! FMOD ERROR: " << result << std::endl;
		}

		studioSystem = nullptr;
		system = nullptr;
	}
}

void AudioManager::Update(){
	Scene* currentScene = SceneManager::CurrentScene();

	std::vector<AudioListener*> alList = std::vector<AudioListener*>(); //Temporary AudioListener holder
	std::vector<AudioListener*> audioListeners = std::vector<AudioListener*>();

	std::vector<AudioSource*> asList = std::vector<AudioSource*>(); //Temporary AudioSource holder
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
	//TODO - Swap out int with proper iterator
	for(int i = 0; i < audioListeners.size(); i++){
		FMOD_VECTOR pos = audioListeners[i]->Position();
		FMOD_VECTOR vel = audioListeners[i]->Velocity();
		FMOD_VECTOR forw = audioListeners[i]->Forward();
		FMOD_VECTOR up = audioListeners[i]->Up();
		system->set3DListenerAttributes(i, &pos, &vel, &forw, &up);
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