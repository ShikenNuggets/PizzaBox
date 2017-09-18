#ifndef AUDIO_SOURCE_H
#define AUDIO_SOURCE_H

#include <string>
#include <vector>

#include <fmod.hpp>

namespace Vault{
	class AudioSource{
	public:
		enum SoundType{
			AUDIOSOURCE_2D = 0,
			AUDIOSOURCE_3D = 1
		};

		AudioSource(std::string file_, SoundType soundType_);
		~AudioSource();

		bool Initialize();
		void Destroy();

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