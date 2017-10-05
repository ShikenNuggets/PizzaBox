#ifndef AUDIO_SOURCE_H
#define AUDIO_SOURCE_H

#include <string>
#include <vector>

#include <fmod.hpp>

#include "../Object/Component.h"

namespace Vault{
	class AudioSource : public Component{
	public:
		enum SoundType{
			AUDIOSOURCE_2D = 0,
			AUDIOSOURCE_3D = 1
		};

		AudioSource(std::string file_, SoundType soundType_);
		~AudioSource();

		bool Initialize(GameObject* go_);
		void Destroy();

		void PlayOnce();
		void PlayContinuous();
		void StopContinuous();
	private:
		//Note: We probably don't actually want to store these here
		//We'll just get info from the GameObject's transform when we pass info back to the AudioManager
		Vector3 position;
		Vector3 velocity;

		std::string soundFile;
		FMOD::Sound* sound;
		SoundType soundType;

		std::vector<FMOD::Channel*> loopingChannels;
	};
}

#endif //!AUDIO_SOURCE_H