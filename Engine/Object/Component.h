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
	};
}

#endif //!COMPONENT_H