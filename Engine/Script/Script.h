#ifndef SCRIPT_H
#define SCRIPT_H

#include "../Object/Component.h"

namespace Vault{
	class Script : public Component{
	public:
		Script();
		virtual ~Script();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		bool HasStarted();

		virtual void OnStart();
		virtual void Update(float deltaTime_) = 0;
		virtual void OnDestroy() = 0;
	private:
		bool hasStarted;
	};
}

#endif //!SCRIPT_H