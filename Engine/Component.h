#ifndef COMPONENT_H
#define COMPONENT_H

namespace Vault{
	class Component{
	public:
		Component(){};
		virtual ~Component(){};

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;
		virtual void Update(float deltaTime_) = 0;
	};
}

#endif //!COMPONENT_H