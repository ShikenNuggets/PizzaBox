#ifndef ANIM_ENGINE_H
#define ANIM_ENGINE_H

#include "Animator.h"
#include "Tools/Register.h"

namespace PizzaBox{
	class AnimEngine{
	public:
		static void Initialize();
		static void Destroy();

		static void Update(float deltaTime_);

		static void RegisterAnimator(Animator* animator_);
		static void UnregisterAnimator(Animator* animator_);

		//Delete unwanted compiler generated constructors and assignment operators
		AnimEngine(const AnimEngine&) = delete;
		AnimEngine(AnimEngine&&) = delete;
		AnimEngine& operator=(const AnimEngine&) = delete;
		AnimEngine& operator=(AnimEngine&&) = delete;

	private:
		AnimEngine();

		static AnimEngine* instance;

		Register<Animator> animators;
	};
}

#endif //!ANIM_ENGINE_H