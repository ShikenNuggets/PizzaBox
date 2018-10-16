#include "AudioListener.h"

#include "../Object/GameObject.h"
#include "../Physics/Rigidbody.h"
#include "../Math/Vector.h"
#include "AudioManager.h"

using namespace PizzaBox;

//Initialize the base component and any member variables
AudioListener::AudioListener() : Component(){
}

AudioListener::~AudioListener(){}

bool AudioListener::Initialize(GameObject* go_){
	//GameObject must be a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;
	AudioManager::RegisterListener(this);
	return true;
}

void AudioListener::Destroy(){
	AudioManager::UnregisterListener(this);
	//If we're destroying a component then it's no longer attached to a GameObject
	gameObject = nullptr;
}

FMOD_VECTOR AudioListener::Position(){
	//GameObject must have a transform
	_ASSERT(gameObject->GetTransform() != nullptr);

	//Convert the global position vector to an FMOD vector so that FMOD can use it
	return gameObject->GetTransform()->GlobalPosition().ConvertToFMOD();
}

FMOD_VECTOR AudioListener::Velocity(){
	//If the GameObject has a Rigidbody component, convert it to an FMOD vector so that FMOD can use it
	//Otherwise, just create an empty vector to pass to it
	if(gameObject->GetComponent<Rigidbody>() != nullptr){
		return gameObject->GetComponent<Rigidbody>()->GetLinearVelocity().ConvertToFMOD();
	}else{
		return Vector3(0.0f, 0.0f, 0.0f).ConvertToFMOD();
	}
}

FMOD_VECTOR AudioListener::Forward(){
	//GameObject must have a transform
	_ASSERT(gameObject->GetTransform() != nullptr);

	//Convert the forward vector to an FMOD vector so that FMOD can use it
	return (-gameObject->GetTransform()->GetForward()).ConvertToFMOD();
}

FMOD_VECTOR AudioListener::Up(){
	//Make sure this GameObject has a transform
	_ASSERT(gameObject->GetTransform() != nullptr);

	//Convert the up vector to an FMOD vector so that FMOD can use it
	return gameObject->GetTransform()->GetUp().ConvertToFMOD();
}