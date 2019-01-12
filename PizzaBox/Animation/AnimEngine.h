#ifndef ANIM_ENGINE_H
#define ANIM_ENGINE_H

#include "Animator.h"

namespace PizzaBox{
	class AnimEngine{
	public:
		static bool Initialize();
		static void Destroy();

		static void Update(float deltaTime_);

		static void RegisterAnimator(Animator* animator_);
		static void UnregisterAnimator(Animator* animator_);

	private:
		static std::vector<Animator*> animators;
	};
}

#endif //!ANIM_ENGINE_H