#ifndef AUDIO_LISTENER_H
#define AUDIO_LISTENER_H

#include <fmod.hpp>

#include "../Object/Component.h"
#include "../Math/Vector3.h"

namespace Vault{
	class AudioListener : public Component{
	public:
		AudioListener();
		~AudioListener();

		bool Initialize(GameObject* go_);
		void Destroy();

		FMOD_VECTOR Position();
		FMOD_VECTOR Velocity();
		FMOD_VECTOR Forward();
		FMOD_VECTOR Up();
	private:
		//TODO - We don't actually want to store these here
		//We should get them transform once that's implemented
		Vector3 forwardVector;
		Vector3 upVector;
	};
}

#endif //!AUDIO_LISTENER_H