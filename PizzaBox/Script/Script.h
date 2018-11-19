#ifndef SCRIPT_H
#define SCRIPT_H

#include "../Object/Component.h"

enum class UIEvent
{
	OnClick,
	OnRelease,
};
namespace PizzaBox{
	class Script : public Component{
		//This allows the ScriptManager to access private member variables and functions of this
		friend class ScriptManager;

	public:
		Script();
		virtual ~Script();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		bool HasStarted();
		
		virtual void OnUI(UIEvent event_);
		virtual void OnStart();
		virtual void Update(const float deltaTime_) = 0;
		virtual void OnDestroy() = 0;
		virtual void OnCollision(const GameObject* const other_);
	private:
		bool hasStarted;
	};
}

#endif //!SCRIPT_H