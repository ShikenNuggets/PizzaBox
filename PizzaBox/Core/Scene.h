#ifndef SCENE_H
#define SCENE_H

#include <queue>
#include <algorithm>

#include "../Object/GameObject.h"
#include "../Graphics/Sky/Sky.h"

namespace PizzaBox{
	class Scene{
	public:
		Scene();
		virtual ~Scene();

		virtual bool Initialize() = 0;
		virtual void Destroy();

		bool Update();

		template <class T> T* CreateObject(const Vector3& pos_ = Vector3(), const Euler& rot_ = Euler(), const Vector3& scale_ = Vector3(1.0f, 1.0f, 1.0f)){
			static_assert(std::is_base_of<GameObject, T>::value, "T must inherit from GameObject");
			return CreateObject<T>(nullptr, pos_, rot_, scale_);
		}

		template <class T> T* CreateObject(GameObject* parent_, const Vector3& pos_ = Vector3(), const Euler& rot_ = Euler(), const Vector3& scale_ = Vector3(1.0f, 1.0f, 1.0f)){
			static_assert(std::is_base_of<GameObject, T>::value, "T must inherit from GameObject");

			T* t = new T();

			if(parent_ != nullptr){
				parent_->AddChild(t);
			}

			//t->GetTransform()->SetParent(parent_);
			t->GetTransform()->SetPosition(pos_);
			t->GetTransform()->SetRotation(rot_);
			t->GetTransform()->SetScale(scale_);

			if(parent_ == nullptr){
				createQueue.push(t);
			}
			return t;
		}

		void DestroyObject(GameObject* go_);

		template <class T> T* GetComponentInScene(){
			T* component = nullptr;

			//Go through every object in the scene
			for(GameObject* go : gameObjectList){
				//If this object has a component of type T, grab it and return it
				component = go->GetComponent<T>();
				if(component != nullptr){
					return component;
				}

				//If any of this object's children have a component of type T, grab it and return it
				component = go->GetComponentInChildren<T>();
				if(component != nullptr){
					return component;
				}
			}

			//If no component is found, return nullptr
			return nullptr;
		}

		template <class T> std::vector<T*> GetComponentsInScene(){
			std::vector<T*> tmp = std::vector<T*>();
			std::vector<T*> componentsInScene = std::vector<T*>();

			//Go through ever GameObject in the scene
			for(GameObject* go : gameObjectList){
				//Grab all components in this object's family and add it to our list
				tmp = go->GetComponentsInFamily<T>();
				for(T* t : tmp){
					componentsInScene.push_back(t);
				}
			}

			return componentsInScene;
		}

		GameObject* FindWithTag(const std::string& tag_);
		std::vector<GameObject*> FindObjectsWithTag(const std::string& tag_);

		Sky* GetSky();
		void SetSky(Sky* sky_);

	private:
		std::vector<GameObject*> gameObjectList;
		Sky *sky;
		std::queue<GameObject*> createQueue;
		std::queue<GameObject*> destroyQueue;
		std::queue<Sky*> skyQueue;
	};
}

#endif //!SCENE_H