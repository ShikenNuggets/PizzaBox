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

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Update();
		void PlayOnce();
		void StopOnce();
		void PlayContinuous();
		void StopContinuous();
	private:
		std::string soundFile;
		SoundType soundType;
		FMOD::Sound* sound;
		std::vector<FMOD::Channel*> playingChannels;
		std::vector<FMOD::Channel*> loopingChannels;

		FMOD::Channel* Play(FMOD_MODE mode);
		void StopAll();
	};
}

#endif //!AUDIO_SOURCE_H