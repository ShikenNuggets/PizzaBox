#include "AudioSource.h"

#include <iostream>

#include "AudioManager.h"
#include "../Object/GameObject.h"
#include "../Tools/Debug.h"

using namespace Vault;

AudioSource::AudioSource(std::string file_, SoundType soundType_) : Component(), soundFile(file_), sound(nullptr), soundType(soundType_){
}

AudioSource::~AudioSource(){
}

bool AudioSource::Initialize(GameObject* go_){
	if(go_ == nullptr){
		Debug::LogError("Invalid GameObject* passed to AudioSource Component!");
		return false;
	}

	gameObject = go_;

	FMOD_RESULT result = FMOD_OK;

	//You can use the FMOD_NONBLOCKING flag to load the sound asynchronously
	//We'll probably want this eventually, but for now synchronous is fine
	if(soundType == SoundType::AUDIOSOURCE_2D){
		result = AudioManager::System()->createSound(soundFile.c_str(), FMOD_2D, 0, &sound);
	}else if(soundType == SoundType::AUDIOSOURCE_3D){
		result = AudioManager::System()->createSound(soundFile.c_str(), FMOD_3D, 0, &sound);
	}else{
		//This shouldn't even be possible but lets check for it anyway
		Debug::LogError("Invalid SoundType was passed in!");
		return false;
	}

	if(result != FMOD_OK){
		Debug::LogError("Sound could not be created! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
		return false;
	}

	return true;
}

void AudioSource::Destroy(){
	StopContinuous();

	FMOD_RESULT result = FMOD_OK;

	if(sound != nullptr){
		result = sound->release();

		if(result != FMOD_OK){
			Debug::LogError("Sound was not properly released! FMOD Error Code: " + std::to_string(result));
			std::cout << "FMOD Error: " << result << std::endl;
		}

		sound = nullptr;
	}

	gameObject = nullptr;
}

void AudioSource::Update(){
	if(soundType == SoundType::AUDIOSOURCE_2D){
		return;
	}

	FMOD_RESULT result = FMOD_OK;

	const FMOD_VECTOR _pos = gameObject->GetTransform()->GetPosition().ConvertToFMOD(); //Position in 3D space
	//TODO - Need a way to get the current velocity from the Rigidbody
	const FMOD_VECTOR _vel = { 0.0f, 0.0f, 0.0f }; //Velocity in m/s

	for(FMOD::Channel* channel : loopingChannels){
		result = channel->set3DAttributes(&_pos, &_vel);

		if(result != FMOD_OK){
			Debug::LogError("Channel attributes could not be set! FMOD Error Code: " + std::to_string(result));
			std::cout << "FMOD Error: " << result << std::endl;
		}
	}
}

void AudioSource::PlayOnce(){
	FMOD_RESULT result = FMOD_OK;
	FMOD::Channel* channel = nullptr; //FMOD keeps track of channels on its own, so we don't need to worry about cleaning this up

	result = AudioManager::System()->playSound(sound, 0, true, &channel);
	if(result != FMOD_OK){
		Debug::LogError("Sound could not be played! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
	}

	if(soundType == SoundType::AUDIOSOURCE_3D){
		const FMOD_VECTOR _pos = gameObject->GetTransform()->GetPosition().ConvertToFMOD(); //Position in 3D space
		//TODO - Need a way to get the current velocity from the Rigidbody
		const FMOD_VECTOR _vel = { 0.0f, 0.0f, 0.0f }; //Velocity in m/s

		result = channel->set3DAttributes(&_pos, &_vel);
		if(result != FMOD_OK){
			Debug::LogError("Channel attributes could not be set! FMOD Error Code: " + std::to_string(result));
			std::cout << "FMOD Error: " << result << std::endl;
		}
	}

	channel->setMode(FMOD_LOOP_OFF);

	//Unpause the sound to play it
	result = channel->setPaused(false);
	if(result != FMOD_OK){
		Debug::LogError("Channel could not be unpaused! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
	}
}

void AudioSource::PlayContinuous(){
	FMOD_RESULT result = FMOD_OK;
	FMOD::Channel* channel = nullptr; //FMOD keeps track of channels on its own, so we don't need to worry about cleaning this up

	result = AudioManager::System()->playSound(sound, 0, true, &channel);
	if(result != FMOD_OK){
		Debug::LogError("Sound could not be played! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
	}

	if(soundType == SoundType::AUDIOSOURCE_3D){
		const FMOD_VECTOR _pos = gameObject->GetTransform()->GetPosition().ConvertToFMOD(); //Position in 3D space
		//TODO - Need a way to get the current velocity from the Rigidbody
		const FMOD_VECTOR _vel = { 0.0f, 0.0f, 0.0f }; //Velocity in m/s

		result = channel->set3DAttributes(&_pos, &_vel);
		if(result != FMOD_OK){
			Debug::LogError("Channel attributes could not be set! FMOD Error Code: " + std::to_string(result));
			std::cout << "FMOD Error: " << result << std::endl;
		}
	}

	channel->setMode(FMOD_LOOP_NORMAL);

	//Unpause the sound to play it
	result = channel->setPaused(false);
	if(result != FMOD_OK){
		Debug::LogError("Channel could not be unpaused! FMOD Error Code: " + std::to_string(result));
		std::cout << "FMOD Error: " << result << std::endl;
	}

	loopingChannels.push_back(channel);
}

void AudioSource::StopContinuous(){
	for(FMOD::Channel* channel : loopingChannels){
		channel->stop();
	}

	loopingChannels.clear();
	loopingChannels.shrink_to_fit();
}