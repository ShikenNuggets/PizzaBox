#include "AudioSource.h"

#include <iostream>

#include "AudioManager.h"

using namespace Vault;

AudioSource::AudioSource(std::string file_, SoundType soundType_) : Component(), soundFile(file_), sound(nullptr), soundType(soundType_){
}

AudioSource::~AudioSource(){
}

bool AudioSource::Initialize(GameObject* go_){
	gameObject = go_;

	FMOD_RESULT result;

	//You can use the FMOD_NONBLOCKING flag to load the sound asynchronously
	//We'll probably want this eventually, but for now synchronous is fine
	if(soundType == AUDIOSOURCE_2D){
		result = AudioManager::System()->createSound(soundFile.c_str(), FMOD_2D, 0, &sound);
	}else if(soundType == AUDIOSOURCE_3D){
		result = AudioManager::System()->createSound(soundFile.c_str(), FMOD_3D, 0, &sound);
	}

	if(result != FMOD_OK){
		std::cout << "Error! Sound could not be loaded! FMOD Error: " << result << std::endl;
		return false;
	}

	return true;
}

void AudioSource::Destroy(){
	FMOD_RESULT result;

	if(sound != nullptr){
		result = sound->release();
		if(result != FMOD_OK){
			std::cout << "Error! Sound was not properly released! FMOD Error: " << result << std::endl;
		}

		sound = nullptr;
	}

	gameObject = nullptr;
}

void AudioSource::PlayOnce(){
	FMOD_RESULT result;
	FMOD::Channel* channel; //FMOD keeps track of channels on its own, so we don't need to worry about cleaning this up

	result = AudioManager::System()->playSound(sound, 0, true, &channel);
	if(result != FMOD_OK){
		std::cout << "Error! Sound could not be played! FMOD Error: " << result << std::endl;
	}

	const FMOD_VECTOR _pos = { position.x, position.y, position.z }; //Position in 3D space
	const FMOD_VECTOR _vel = { velocity.x, velocity.y, velocity.z }; //Velocity in m/s

	result = channel->set3DAttributes(&_pos, &_vel);
	if(result != FMOD_OK){
		std::cout << "Error! Channel attributes could not be set! FMOD Error: " << result << std::endl;
	}

	channel->setMode(FMOD_LOOP_OFF);

	//Unpause the sound to play it
	result = channel->setPaused(false);
	if(result != FMOD_OK){
		std::cout << "Error! Channel could not be unpaused! FMOD Error: " << result << std::endl;
	}
}

void AudioSource::PlayContinuous(){
	FMOD_RESULT result;
	FMOD::Channel* channel; //FMOD keeps track of channels on its own, so we don't need to worry about cleaning this up

	result = AudioManager::System()->playSound(sound, 0, true, &channel);
	if(result != FMOD_OK){
		std::cout << "Error! Sound could not be played! FMOD Error: " << result << std::endl;
	}

	const FMOD_VECTOR _position = { position.x, position.y, position.z }; //Position in 3D space
	const FMOD_VECTOR _velocity = { velocity.x, velocity.y, velocity.z }; //Velocity in m/s

	result = channel->set3DAttributes(&_position, &_velocity);
	if(result != FMOD_OK){
		std::cout << "Error! Channel attributes could not be set! FMOD Error: " << result << std::endl;
	}

	channel->setMode(FMOD_LOOP_NORMAL);

	//Unpause the sound to play it
	result = channel->setPaused(false);
	if(result != FMOD_OK){
		std::cout << "Error! Channel could not be unpaused! FMOD Error: " << result << std::endl;
	}
}

void AudioSource::StopContinuous(){
	for(FMOD::Channel* channel : loopingChannels){
		channel->stop();
	}

	loopingChannels.clear();
	loopingChannels.shrink_to_fit();
}