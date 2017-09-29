#ifndef COMPONENT_H
#define COMPONENT_H

#include "Transform.h"
#include "../Graphics/Shader.h"


namespace Vault{
	class Component{
	public:
		Component(){};
		virtual ~Component(){};

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;
		virtual void Input(Transform* transform) = 0;
		virtual void Update(Transform* transform, float deltaTime_) = 0;
		virtual void Render(Transform* transform, Shader* shader) = 0;
	};
}

#endif //!COMPONENT_H