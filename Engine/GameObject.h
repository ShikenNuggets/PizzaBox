#include <vector>
#include "Graphics\Shader.h"
#include "Transform.h"
#include "Component.h"

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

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
		void Render(Shader shader);

		Transform GetTransform();
	private:
		Transform transform;
		std::vector<GameObject*> childrens;
		std::vector<Component*> components;
	};//end of class GameObject
}

#endif //!GAME_OBJECT_H