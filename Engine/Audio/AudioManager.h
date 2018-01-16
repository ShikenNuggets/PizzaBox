#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <fmod_studio.hpp>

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

		//Get rid of unwanted compiler-generated constructors, assignment operators and destructors
		AudioManager() = delete;
		AudioManager(const AudioManager&) = delete;
		AudioManager(AudioManager&&) = delete;
		AudioManager& operator=(const AudioManager&) = delete;
		AudioManager& operator=(AudioManager&&) = delete;
		~AudioManager() = delete;
	};
}

#endif //!AUDIO_MANAGER_H