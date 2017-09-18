#include "AudioManager.h"

using namespace Vault;

AudioManager* AudioManager::instance = nullptr;

AudioManager::AudioManager() : studioSystem(nullptr){
}

AudioManager::~AudioManager(){
}

AudioManager* AudioManager::Instance(){
	if(instance == nullptr){
		instance = new AudioManager();
	}

	return instance;
}

bool AudioManager::Initialize(){
	FMOD_RESULT result;

	//Create the FMOD Studio System and check if the operation was successful
	result = FMOD::Studio::System::create(&(Instance()->studioSystem));
	if(result != FMOD_OK){
		std::cout << "Error: FMOD Studio System could not be created! FMOD ERROR: " << result << std::endl;
		return false;
	}

	result = Instance()->studioSystem->getLowLevelSystem(&(Instance()->system));
	if(result != FMOD_OK){
		std::cout << "Error: Could not get the Low Level System! FMOD ERROR: " << result << std::endl;
		return false;
	}

	unsigned int version;
	result = Instance()->system->getVersion(&version);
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
	result = Instance()->studioSystem->initialize(1024, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, 0);
	if(result != FMOD_OK){
		std::cout << "Error: FMOD Studio System could not be initialized! FMOD ERROR: " << result << std::endl;
		return false;
	}

	//Set the maximum number of audible voices
	//system->setSoftwareChannels(64);

	return true;
}

void AudioManager::Destroy(){
	if(instance == nullptr){
		return;
	}

	FMOD_RESULT result;
	result = Instance()->studioSystem->release();
	if(result != FMOD_OK){
		std::cout << "Error: FMOD Studio System was not released! FMOD ERROR: " << result << std::endl;
	}

	Instance()->studioSystem = nullptr;
	Instance()->system = nullptr;

	delete instance;
	instance = nullptr;
}

void AudioManager::Update(){
	//Audio Listener(s) need to be updated every frame
	for(unsigned int i = 0; i < audioListeners.size(); i++){
		FMOD_VECTOR pos = audioListeners[i]->Position();
		FMOD_VECTOR vel = audioListeners[i]->Velocity();
		FMOD_VECTOR forw = audioListeners[i]->Forward();
		FMOD_VECTOR up = audioListeners[i]->Up();
		system->set3DListenerAttributes(i, &pos, &vel, &forw, &up);
	}

	studioSystem->update();
}

void AudioManager::ReverbEffect(){
	//Some random code I found for making a reverb effect
	//No idea how to actually implement it though, so it stays private for now
	FMOD_RESULT result;

	FMOD::Reverb3D* reverb;
	result = system->createReverb3D(&reverb);
	reverb->setProperties(new FMOD_REVERB_PROPERTIES(FMOD_PRESET_CONCERTHALL));

	FMOD_VECTOR pos = { -10.0f, 0.0f, 0.0f };
	float mindist = 10.0f;
	float maxdist = 20.0f;
	reverb->set3DAttributes(&pos, mindist, maxdist);

	FMOD_VECTOR listenerpos  = { 0.0f, 0.0f, -1.0f };
	system->set3DListenerAttributes(0, &listenerpos, 0, 0, 0);
}

FMOD::Studio::System* AudioManager::StudioSystem(){
	return studioSystem;
}

FMOD::System* AudioManager::System(){
	return system;
}