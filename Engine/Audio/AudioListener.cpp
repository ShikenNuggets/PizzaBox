#include "AudioListener.h"

#include "../Object/GameObject.h"
#include "../Physic/Rigidbody.h"
#include "../Math/Vector3.h"

using namespace Vault;

AudioListener::AudioListener() : Component(){
}

AudioListener::~AudioListener(){}

bool AudioListener::Initialize(GameObject* go_){
	//Check if the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;
	return true;
}

void AudioListener::Destroy(){
	gameObject = nullptr;
}

FMOD_VECTOR AudioListener::Position(){
	//Make sure this GameObject actually has a transform
	_ASSERT(gameObject->GetTransform() != nullptr);

	return gameObject->GetTransform()->GetPosition().ConvertToFMOD();
}

FMOD_VECTOR AudioListener::Velocity(){
	//TODO - Need a way to get the current velocity from the Rigidbody
	if(gameObject->GetComponent<Rigidbody>()){
		//return gameObject->GetComponent<Rigidbody>().velocity.ConvertToFMOD();
	}

	return Vector3(0.0f, 0.0f, 0.0f).ConvertToFMOD();
}

FMOD_VECTOR AudioListener::Forward(){
	//Make sure this GameObject actually has a transform
	_ASSERT(gameObject->GetTransform() != nullptr);

	return VaultMath::Normalize(gameObject->GetTransform()->GetForward()).ConvertToFMOD();
}

FMOD_VECTOR AudioListener::Up(){
	//Make sure this GameObject actually has a transform
	_ASSERT(gameObject->GetTransform() != nullptr);

	return VaultMath::Normalize(gameObject->GetTransform()->GetUp()).ConvertToFMOD();
}