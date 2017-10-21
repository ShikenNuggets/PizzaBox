#ifndef AUDIO_SOURCE_H
#define AUDIO_SOURCE_H

#include <string>
#include <vector>

#include <fmod.hpp>

#include "../Object/Component.h"

namespace Vault{
	class AudioSource : public Component{
	public:
		enum class SoundType{
			AUDIOSOURCE_2D,
			AUDIOSOURCE_3D
		};

		AudioSource(std::string file_, SoundType soundType_ = SoundType::AUDIOSOURCE_3D);
		~AudioSource();

		bool Initialize(GameObject* go_);
		void Destroy();

		void Update();
		void PlayOnce();
		void PlayContinuous();
		void StopContinuous();
	private:
		std::string soundFile;
		FMOD::Sound* sound;
		SoundType soundType;

		std::vector<FMOD::Channel*> loopingChannels;
	};
}

#endif //!AUDIO_SOURCE_H