#ifndef COMPONENT_H
#define COMPONENT_H

#include "Transform.h"
#include "../Graphics/Shader.h"

namespace Vault{
	class Component{
	public:
		Component(){};
		virtual ~Component(){};

		virtual bool Initialize(class GameObject* go_) = 0;
		virtual void Destroy() = 0;
		void SetEnable(bool enable_) {
			enable = enable_;
		}
		bool GetEnable() {
			return enable;
		}
	private:
		bool enable = true;
	protected:
		class GameObject* gameObject;
	};
}

#endif //!COMPONENT_H