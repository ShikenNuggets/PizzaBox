#include "AudioListener.h"

#include "AudioManager.h"
#include "../Object/GameObject.h"
#include "../Physic/Rigidbody.h"

using namespace Vault;

AudioListener::AudioListener() : Component(), forwardVector(Vector3(0.0f, 0.0f, -1.0f)), upVector(Vector3(0.0f, 1.0f, 0.0f)){
}

AudioListener::~AudioListener(){
}

bool AudioListener::Initialize(GameObject* go_){
	gameObject = go_;
	return true;
}

void AudioListener::Destroy(){
	gameObject = nullptr;
}

FMOD_VECTOR AudioListener::Position(){
	Vector3 position = gameObject->GetTransform()->GetPosition();
	FMOD_VECTOR pos = { position.x, position.y, position.z };
	return pos;
}

FMOD_VECTOR AudioListener::Velocity(){
	Vector3 velocity = Vector3(0.0f, 0.0f, 0.0f);
	//TODO - Need a way to get the current velocity from the Rigidbody
	//if(gameObject->GetComponent<Rigidbody>()){
		//velocity = gameObject->GetComponent<Rigidbody>().velocity;
	//}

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