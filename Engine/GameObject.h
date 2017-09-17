#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <vector>
#include "Transform.h"
#include "Component.h"

namespace Vault {
	class GameObject {
	public:
		GameObject();
		~GameObject();

		bool Initialize();
		void Destroy();
		void AddChild(GameObject* child_);
		void AddComponent(Component* component_);

		void Input();
		void Update(float deltaTime_);
		void Render(class Shader shader);

		Transform* GetTransform();
	private:
		Transform* transform;
		std::vector<GameObject*> childrens;
		std::vector<Component*> components;
	};//end of class GameObject
}

#endif //!GAME_OBJECT_H