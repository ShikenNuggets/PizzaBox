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
		static bool Initialize();
		static void Destroy();

		static void Update();

		static FMOD::Studio::System* StudioSystem();
		static FMOD::System* System();
	private:
		static FMOD::Studio::System* studioSystem;
		static FMOD::System* system;

		static std::vector<AudioListener*> audioListeners;

		static void ReverbEffect();
	};
}

#endif //!AUDIO_MANAGER_H