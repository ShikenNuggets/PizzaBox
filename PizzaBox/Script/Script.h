#ifndef SCRIPT_H
#define SCRIPT_H

#include <queue>

#include "Object/Component.h"

namespace PizzaBox{
	enum class UIEvent{
		OnClick,
		OnRelease,
	};
	
	class Script : public Component{
	public:
		Script();
		virtual ~Script();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		bool HasStarted();
		
		virtual void OnStart();
		virtual void Update(const float deltaTime_) = 0;
		virtual void OnDestroy() = 0;

		virtual void OnCollision(GameObject* other_);
		virtual void OnCollisionStay(GameObject* other_);
		virtual void OnCollisionExit(GameObject* other_);
		
		virtual void OnUI(UIEvent event_);

		void RegisterCollisionEnter(GameObject* other_);
		void RegisterCollisionStay(GameObject* other_);
		void RegisterCollisionExit(GameObject* other_);

	private:
		//This allows the ScriptManager to access private member variables and functions of this
		friend class ScriptManager;

		bool hasStarted;
		std::queue<GameObject*> collisionEnterQueue;
		std::queue<GameObject*> collisionStayQueue;
		std::queue<GameObject*> collisionExitQueue;
	};
}

#endif //!SCRIPT_H