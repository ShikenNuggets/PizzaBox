#ifndef ANIM_ENGINE_H
#define ANIM_ENGINE_H

namespace PizzaBox{
	class AnimEngine{
	public:
		static bool Initialize();
		static void Destroy();

		static void Update(float deltaTime_);
	};
}

#endif //!ANIM_ENGINE_H