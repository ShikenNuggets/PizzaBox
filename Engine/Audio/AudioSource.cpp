#include "AudioSource.h"

#include <fmod_errors.h>

#include "../Resource/ResourceManager.h"
#include "AudioManager.h"
#include "../Object/GameObject.h"
#include "../Tools/Debug.h"
#include "../Physic/Rigidbody.h"

using namespace Vault;

AudioSource::AudioSource(const std::string file_, const SoundType type_) : Component(), soundFile(file_), soundType(type_), sound(nullptr){
	//Make sure an actual file path is being passed in and not just an empty string
	_ASSERT(!soundFile.empty());
}

AudioSource::~AudioSource(){
}

bool AudioSource::Initialize(GameObject* go_){
	//Make sure the GameObject pointer is valid
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	sound = ResourceManager::LoadResource<AudioResource>(soundFile);
	if(sound == nullptr){
		Debug::LogError("Could not load sound file!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void AudioSource::Destroy(){
	//Stop any playing or looping channels
	StopAll();

	if(sound != nullptr){
		ResourceManager::UnloadResource(soundFile);
		sound = nullptr;
	}

	gameObject = nullptr;
}

void AudioSource::Update(){
	if(soundType == SoundType::AUDIOSOURCE_2D){
		//2D sounds don't use positional information, so we don't need to do anything here if the sound is 2D
		return;
	}

	FMOD_VECTOR _pos = gameObject->GetTransform()->GetPosition().ConvertToFMOD(); //Position in 3D space
	FMOD_VECTOR _vel;
	//If this object has a Rigidbody, use the Rigidbody's velocity
	if(gameObject->GetComponent<Rigidbody>() != nullptr){
		_vel = gameObject->GetComponent<Rigidbody>()->GetVelocity().ConvertToFMOD();
	//Otherwise just use a zero vector
	}else{
		_vel = Vector3(0.0f, 0.0f, 0.0f).ConvertToFMOD();
	}

	for(FMOD::Channel* channel : loopingChannels){
		FMOD_RESULT result = channel->set3DAttributes(&_pos, &_vel);
		if(result != FMOD_OK){
			Debug::LogError("Channel attributes could not be set! FMOD Error: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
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
	FMOD_RESULT result;
	FMOD::Channel* channel = nullptr;

	//Start the sound paused so we can change it's attributes before the user hears anything
	//If we don't do this the audio may 'pop' when we change the attributes
	if(soundType == SoundType::AUDIOSOURCE_2D){
		result = AudioManager::System()->playSound(sound->Sound2D(), 0, true, &channel);
	}else if(soundType == SoundType::AUDIOSOURCE_3D){
		result = AudioManager::System()->playSound(sound->Sound3D(), 0, true, &channel);
	}

	if(result != FMOD_OK){
		Debug::LogError("Sound could not be played! FMOD Error: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
		return nullptr;
	}

	//If it's 3D audio then we need to worry about position and velocity information
	if(soundType == SoundType::AUDIOSOURCE_3D){
		const FMOD_VECTOR _pos = gameObject->GetTransform()->GetPosition().ConvertToFMOD(); //Position in 3D space
		//TODO - Need a way to get the current velocity from the Rigidbody
		const FMOD_VECTOR _vel = { 0.0f, 0.0f, 0.0f }; //Velocity in m/s

		result = channel->set3DAttributes(&_pos, &_vel);
		if(result != FMOD_OK){
			Debug::LogError("Channel attributes could not be set! FMOD Error: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
			return nullptr;
		}
	}

	//Set whether the channel is looping or not
	result = channel->setMode(mode);
	if(result != FMOD_OK){
		Debug::LogError("Channel mode could not be set! FMOD Error: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
		return nullptr;
	}

	//Unpause the sound to play it
	result = channel->setPaused(false);
	if(result != FMOD_OK){
		Debug::LogError("Channel could not be unpaused! FMOD Error: " + std::string(FMOD_ErrorString(result)), __FILE__, __LINE__);
		return nullptr;
	}

	return channel;
}

void AudioSource::StopAll(){
	StopOnce();
	StopContinuous();
}