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
		GameObject* GetChild(int index);
		void AddComponent(Component* component_);

		//TODO - Replace int with size_t
		//TODO - Test this
		template <class T> void RemoveComponent(){
			T* comp = nullptr;

			for(int i = 0; i < components.size(); i++){
				comp = dynamic_cast<T*>(components[i]);

				if(comp != nullptr){
					components.erase(components.begin() + i);
				}
			}

			return nullptr;
		}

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

		template <class T> T* GetComponentInChildren(){
			T* comp = nullptr;

			for(GameObject* go : childrens){
				comp = go->GetComponent<T>();

				if(comp != nullptr){
					return comp;
				}
			}

			return nullptr;
		}

		template <class T> std::vector<T*> GetComponentsInChildren(){
			T* comp;
			std::vector<T*> compList = std::vector<T*>();

			for(GameObject* go : childrens){
				comp = go->GetComponent<T>();

				if(comp != nullptr){
					compList.push_back(comp);
				}
			}

			return compList;
		}

		template <class T> std::vector<T*> GetComponentsInFamily(){
			std::vector<T*> compList = GetComponentsInChildren<T>();

			T* comp;
			comp = GetComponent<T>();
			
			if(comp != nullptr){
				compList.push_back(comp);
			}

			return compList;
		}

	private:
		Transform* transform;
		std::vector<GameObject*> childrens;
		std::vector<Component*> components;
	};
}
#endif //!GAME_OBJECT_H