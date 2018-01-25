#include "AudioResource.h"

#include <fmod_errors.h>

#include "AudioManager.h"
#include "../Tools/Debug.h"

using namespace Vault;

AudioResource::AudioResource(const std::string file_) : Resource(file_), sound2D(nullptr), sound3D(nullptr){
}

AudioResource::~AudioResource(){
}

bool AudioResource::Load(){
	//Load the sound as a 2D sound
	FMOD_RESULT result = AudioManager::System()->createSound(fileName.c_str(), FMOD_2D, 0, &sound2D);
	if(result != FMOD_OK){
		Debug::LogError("Sound could not be created! FMOD Error Code: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
		return false;
	}

	//Load the sound as a 3D sound
	result = AudioManager::System()->createSound(fileName.c_str(), FMOD_3D, 0, &sound3D);
	if(result != FMOD_OK){
		Debug::LogError("Sound could not be created! FMOD Error Code: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
		return false;
	}

	return true;
}

void AudioResource::Unload(){
	FMOD_RESULT result;

	//Unload tht 2D sound
	if(sound2D != nullptr){
		result = sound2D->release();
		if(result != FMOD_OK){
			Debug::LogError("Sound was not properly released! FMOD Error: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
		}

		sound2D = nullptr;
	}

	//Unload the 3D sound
	if(sound3D != nullptr){
		result = sound3D->release();
		if(result != FMOD_OK){
			Debug::LogError("Sound was not properly released! FMOD Error: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
		}

		sound3D = nullptr;
	}
}

FMOD::Sound* AudioResource::Sound2D(){
	return sound2D;
}

FMOD::Sound* AudioResource::Sound3D(){
	return sound3D;
}