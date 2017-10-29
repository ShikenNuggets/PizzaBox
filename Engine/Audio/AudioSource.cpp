#include "AudioSource.h"

#include <fmod_errors.h>

#include "AudioManager.h"
#include "../Object/GameObject.h"
#include "../Tools/Debug.h"

using namespace Vault;

AudioSource::AudioSource(std::string file_, SoundType soundType_) : Component(), soundFile(file_), sound(nullptr), soundType(soundType_){
	//Make sure an actual file path is being passed in and not just an empty string
	_ASSERT(file_ != "");
}

AudioSource::~AudioSource(){
}

bool AudioSource::Initialize(GameObject* go_){
	//Make sure the GameObject pointer is valid
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	FMOD_MODE mode;
	if(soundType == SoundType::AUDIOSOURCE_2D){
		mode = FMOD_2D;
	}else if(soundType == SoundType::AUDIOSOURCE_3D){
		mode = FMOD_3D;
	}

	//You can use the FMOD_NONBLOCKING flag to load the sound asynchronously
	//We'll probably want this eventually, but for now synchronous is fine
	FMOD_RESULT result = AudioManager::System()->createSound(soundFile.c_str(), mode, 0, &sound);
	if(result != FMOD_OK){
		Debug::LogError("Sound could not be created! FMOD Error Code: " + std::string(FMOD_ErrorString(result)));
		return false;
	}

	return true;
}

void AudioSource::Destroy(){
	//Stop any playing or looping channels
	StopAll();

	if(sound != nullptr){
		FMOD_RESULT result = sound->release();
		if(result != FMOD_OK){
			Debug::LogError("Sound was not properly released! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		}

		sound = nullptr;
	}

	gameObject = nullptr;
}

void AudioSource::Update(){
	if(soundType == SoundType::AUDIOSOURCE_2D){
		//2D sounds don't use positional information, so we don't need to do anything here if the sound is 2D
		return;
	}

	const FMOD_VECTOR _pos = gameObject->GetTransform()->GetPosition().ConvertToFMOD(); //Position in 3D space
	//TODO - Need a way to get the current velocity from the Rigidbody
	const FMOD_VECTOR _vel = { 0.0f, 0.0f, 0.0f }; //Velocity in m/s

	for(FMOD::Channel* channel : loopingChannels){
		FMOD_RESULT result = channel->set3DAttributes(&_pos, &_vel);
		if(result != FMOD_OK){
			Debug::LogError("Channel attributes could not be set! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		}
	}
}

void AudioSource::PlayOnce(){
	FMOD::Channel* channel = Play(FMOD_LOOP_OFF);

	if(channel != nullptr){
		playingChannels.push_back(channel);
	}
}

void AudioSource::StopOnce(){
	for(FMOD::Channel* channel : playingChannels){
		//FMOD keeps track of channels on its own, so we don't need to worry about deleting this
		channel->stop();
		channel = nullptr;
	}

	playingChannels.clear();
	playingChannels.shrink_to_fit();
}

void AudioSource::PlayContinuous(){
	FMOD::Channel* channel = Play(FMOD_LOOP_NORMAL);

	if(channel != nullptr){
		loopingChannels.push_back(channel);
	}
}

void AudioSource::StopContinuous(){
	for(FMOD::Channel* channel : loopingChannels){
		//FMOD keeps track of channels on its own, so we don't need to worry about deleting this
		channel->stop();
		channel = nullptr;
	}

	loopingChannels.clear();
	loopingChannels.shrink_to_fit();
}

//Function to hold the shared functionality of PlayOnce and PlayContinuous
FMOD::Channel* AudioSource::Play(FMOD_MODE mode){
	FMOD::Channel* channel = nullptr;

	//Start the sound paused so we can change it's attributes before the user hears anything
	//If we don't do this the audio may 'pop' when we change the attributes
	FMOD_RESULT result = AudioManager::System()->playSound(sound, 0, true, &channel);
	if(result != FMOD_OK){
		Debug::LogError("Sound could not be played! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		return nullptr;
	}

	//If it's 3D audio then we need to worry about position and velocity information
	if(soundType == SoundType::AUDIOSOURCE_3D){
		const FMOD_VECTOR _pos = gameObject->GetTransform()->GetPosition().ConvertToFMOD(); //Position in 3D space
		//TODO - Need a way to get the current velocity from the Rigidbody
		const FMOD_VECTOR _vel = { 0.0f, 0.0f, 0.0f }; //Velocity in m/s

		result = channel->set3DAttributes(&_pos, &_vel);
		if(result != FMOD_OK){
			Debug::LogError("Channel attributes could not be set! FMOD Error: " + std::string(FMOD_ErrorString(result)));
			return nullptr;
		}
	}

	//Set whether the channel is looping or not
	result = channel->setMode(mode);
	if(result != FMOD_OK){
		Debug::LogError("Channel mode could not be set! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		return nullptr;
	}

	//Unpause the sound to play it
	result = channel->setPaused(false);
	if(result != FMOD_OK){
		Debug::LogError("Channel could not be unpaused! FMOD Error: " + std::string(FMOD_ErrorString(result)));
		return nullptr;
	}

	return channel;
}

void AudioSource::StopAll(){
	StopOnce();
	StopContinuous();
}