#ifndef SCRIPT_MANAGER_H
#define SCRIPT_MANAGER_H

namespace PizzaBox{
	class ScriptManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void Update(const float deltaTime_);
	};
}

#endif //!SCRIPT_MANAGER_H