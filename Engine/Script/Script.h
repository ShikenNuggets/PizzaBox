#ifndef SCRIPT_H
#define SCRIPT_H

#include "../Object/Component.h"

namespace Vault{
	class Script : Component{
		Script();
		~Script();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		virtual void Update() = 0;
	};
}

#endif //!SCRIPT_H