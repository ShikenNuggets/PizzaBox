#ifndef LUA_H
#define LUA_H

#include "Script.h"
#include "Tools/LuaScript.h"

namespace PizzaBox{
	class Lua : public Script{
	public:
		Lua(const std::string& script_);
		~Lua();

		virtual void OnStart() override;
		virtual void Update(const float deltaTime_) override;
		virtual void OnDestroy() override;

		virtual void OnCollision(const CollisionInfo& info_) override;
		virtual void OnCollisionStay(const CollisionInfo& info_) override;
		virtual void OnCollisionExit(GameObject* other_) override;

		virtual void OnUI(UIEvent event_) override;

	private:
		std::string scriptName;
		LuaScript* script;
	};
}

#endif //!LUA_H