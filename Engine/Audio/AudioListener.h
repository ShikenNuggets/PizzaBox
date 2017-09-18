#ifndef AUDIO_LISTENER_H
#define AUDIO_LISTENER_H

#include <fmod.hpp>

namespace Vault{
	//This will be replaced with the VaultMath Vector3 when this is included in the project
	struct Vector3{
		Vector3(){
			x = y = z = 0.0f;
		}

		float x;
		float y;
		float z;
	};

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