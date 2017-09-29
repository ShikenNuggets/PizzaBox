#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <iostream>
#include <vector>

#include <fmod.hpp>
#include <fmod_studio.hpp>

#include "AudioSource.h"
#include "AudioListener.h"

namespace Vault{
	class AudioManager{
	public:
		static AudioManager* Instance();
		static bool Initialize();
		static void Destroy();

		void Update();

		FMOD::Studio::System* StudioSystem();
		FMOD::System* System();
	private:
		AudioManager();
		~AudioManager();
		static AudioManager* instance;

		FMOD::Studio::System* studioSystem;
		FMOD::System* system;

		std::vector<AudioListener*> audioListeners;

		void ReverbEffect();
	};
}

#endif //!AUDIO_MANAGER_H