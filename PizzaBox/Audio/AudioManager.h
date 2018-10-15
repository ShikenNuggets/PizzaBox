#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <fmod_studio.hpp>

#include "AudioResource.h"
#include "AudioSource.h"
#include "AudioListener.h"
#include "../Math/Vector.h"

namespace PizzaBox{
	class AudioManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void RegisterListener(AudioListener* listener_);
		static void RegisterSource(AudioSource* source_);

		static void UnregisterListener(AudioListener* listener_);
		static void UnregisterSource(AudioSource* source_);

		static void Update();

		static bool CreateSound(std::string filePath, FMOD::Sound** sound2D, FMOD::Sound** sound3D);
		static bool Play(AudioResource* sound, AudioSource::SoundType soundType, FMOD_MODE mode, FMOD::Channel** channel, Vector3 position = Vector3(0.0f, 0.0f, 0.0f), Vector3 velocity = Vector3(0.0f, 0.0f, 0.0f));

	private:
		static FMOD::Studio::System* studioSystem;
		static FMOD::System* system;

		static std::vector<AudioListener*> listeners;
		static std::vector<AudioSource*> sources;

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