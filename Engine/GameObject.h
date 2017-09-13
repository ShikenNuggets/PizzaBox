#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <vector>

#include "Component.h"

namespace Vault{
	class GameObject{
	public:
		GameObject();
		virtual ~GameObject();

		virtual bool Initialize();
		virtual void Destroy();

		virtual void Update(float deltaTime_);
	private:
		std::vector<Component*> components;
	};
}

#endif //!GAME_OBJECT_H