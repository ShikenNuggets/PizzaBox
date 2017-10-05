#include "AudioListener.h"

#include "AudioManager.h"

using namespace Vault;

AudioListener::AudioListener() : position(Vector3(0.0f, 0.0f, 0.0f)), velocity(Vector3(0.0f, 0.0f, 0.0f)), 
								forwardVector(Vector3(0.0f, 0.0f, -1.0f)), upVector(Vector3(0.0f, 1.0f, 0.0f)){
}

AudioListener::~AudioListener(){
}

bool AudioListener::Initialize(){
	return true;
}

void AudioListener::Destroy(){
}

FMOD_VECTOR AudioListener::Position(){
	FMOD_VECTOR pos = { position.x, position.y, position.z };
	return pos;
}

FMOD_VECTOR AudioListener::Velocity(){
	FMOD_VECTOR vel = { velocity.x, velocity.y, velocity.z };
	return vel;
}

FMOD_VECTOR AudioListener::Forward(){
	forwardVector.Normalize();
	FMOD_VECTOR forw = { forwardVector.x, forwardVector.y, forwardVector.z };
	return forw;
}

FMOD_VECTOR AudioListener::Up(){
	upVector.Normalize();
	FMOD_VECTOR up = { upVector.x, upVector.y, upVector.z };
	return up;
}