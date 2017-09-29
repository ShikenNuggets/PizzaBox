#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <vector>
#include "Transform.h"
#include "Component.h"

namespace Vault{
	class GameObject{
	public:
		GameObject();
		~GameObject();

		bool Initialize();
		void Destroy();
		void AddChild(GameObject* child_);
		void AddComponent(Component* component_);

		void Input();
		void Update(float deltaTime_);
		void Render(Shader* shader);

		Transform* GetTransform();

		template <class T> T* GetComponent(){
			T* comp = nullptr;

			for(Component* c : components){
				comp = dynamic_cast<T*>(c);

				if(comp != nullptr){
					return comp;
				}
			}

			return nullptr;
		}
	private:
		Transform* transform;
		std::vector<GameObject*> childrens;
		std::vector<Component*> components;
	};
}
#endif //!GAME_OBJECT_H