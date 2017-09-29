#include "AudioListener.h"

using namespace Vault;

AudioListener::AudioListener() : position(), velocity(), forwardVector(), upVector(){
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
	FMOD_VECTOR forw = { forwardVector.x, forwardVector.y, forwardVector.z };
	return forw;
}

FMOD_VECTOR AudioListener::Up(){
	FMOD_VECTOR up = { upVector.x, upVector.y, upVector.z };
	return up;
}