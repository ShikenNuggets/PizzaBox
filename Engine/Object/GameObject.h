#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <vector>

#include "Transform.h"
#include "Component.h"
#include "../Tools/Debug.h"

namespace Vault{
	class GameObject{
	public:
		GameObject();
		GameObject(const GameObject& go_);
		~GameObject();

		bool Initialize();
		void Destroy();

		void AddChild(GameObject* child_);
		void AddComponent(Component* component_);

		Transform* GetTransform();
		GameObject* GetChild(const unsigned int index);

		template <class T> T* GetComponent(){
			T* comp = nullptr;

			//Check every component on this object
			for(Component* c : components){
				//Cast this Component* to a T* (whatever type of component you're looking for)
				comp = dynamic_cast<T*>(c);
				//If the cast was successful (did not return nullptr), then we have that type of component, so return it
				if(comp != nullptr){
					return comp;
				}
			}

			//If no component of this type was found, return nullptr
			return nullptr;
		}

		template <class T> T* GetComponentInChildren(){
			T* comp = nullptr;

			//Check all children of this GameObject
			for(GameObject* go : children){
				//If the current checked object has this component, return it
				comp = go->GetComponent<T>();
				if(comp != nullptr){
					return comp;
				}

				//If not, check the children of this child for the component
				comp = go->GetComponentInChildren<T>();
				if(comp != nullptr){
					return comp;
				}
			}

			//If no component of this type was found, return nullptr
			return nullptr;
		}

		template <class T> std::vector<T*> GetComponentsInChildren(){
			T* comp = nullptr;
			std::vector<T*> compList = std::vector<T*>();

			//Check all children of this object
			for(GameObject* go : children){
				//If this child has the component, add it to the list
				comp = go->GetComponent<T>();
				if(comp != nullptr){
					compList.push_back(comp);
				}

				//Get all the components from the children of this object and add them to the list
				std::vector<T*> c = go->GetComponentsInChildren<T>();
				for(T* t : c){
					compList.push_back(t);
				}
			}

			return compList;
		}

		template <class T> std::vector<T*> GetComponentsInFamily(){
			//Get all the components on all child objects
			std::vector<T*> compList = GetComponentsInChildren<T>();

			//If the parent also has this component, add it to the list
			T* comp = GetComponent<T>();
			if(comp != nullptr){
				compList.push_back(comp);
			}

			return compList;
		}

		template <class T> void RemoveComponent(){
			T* comp = nullptr;

			for(unsigned int i = 0; i < components.size(); i++){
				comp = dynamic_cast<T*>(components[i]);
				if(comp != nullptr){
					components[i]->Destroy();
					delete components[i];
					components[i] = nullptr;
					components.erase(components.begin() + i);
				}
			}
		}
	private:
		Transform* transform;
		std::vector<GameObject*> children;
		std::vector<Component*> components;
		bool hasInitialized;
	};
}

#endif //!GAME_OBJECT_H