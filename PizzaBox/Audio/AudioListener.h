#ifndef AUDIO_LISTENER_H
#define AUDIO_LISTENER_H

#include <fmod.hpp>

#include "../Object/Component.h"

namespace PizzaBox{
	class AudioListener : public Component{
	public:
		AudioListener();
		~AudioListener();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		FMOD_VECTOR Position();
		FMOD_VECTOR Velocity();
		FMOD_VECTOR Forward();
		FMOD_VECTOR Up();
	};
}

#endif //!AUDIO_LISTENER_H