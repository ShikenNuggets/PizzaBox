#ifndef AUDIO_LISTENER_H
#define AUDIO_LISTENER_H

#include <fmod.hpp>

#include "../Math/Vector3.h"

namespace Vault{
	class AudioListener{
	public:
		AudioListener();
		~AudioListener();

		bool Initialize();
		void Destroy();

		FMOD_VECTOR Position();
		FMOD_VECTOR Velocity();
		FMOD_VECTOR Forward();
		FMOD_VECTOR Up();
	private:
		Vector3 position;
		Vector3 velocity;
		Vector3 forwardVector;
		Vector3 upVector;
	};
}

#endif //!AUDIO_LISTENER_H