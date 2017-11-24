#ifndef SCRIPT_H
#define SCRIPT_H

#include "../Object/Component.h"

namespace Vault{
	class Script : public Component{
	public:
		Script();
		~Script();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		virtual void Update(float deltaTime_) = 0;
	};
}

#endif //!SCRIPT_H