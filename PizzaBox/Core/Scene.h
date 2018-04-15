#ifndef SCENE_H
#define SCENE_H

#include <queue>
#include <algorithm>

#include "../Object/GameObject.h"
#include "../Graphics/SkyComponents/Sky.h"

namespace PizzaBox{
	class Scene{
	public:
		Scene() : gameObjectList(std::vector<GameObject*>()), sky(nullptr){}

		virtual ~Scene(){
			//This shouldn't be necessary but in Debug mode we'll do it anyway just to be safe and avoid memory leaks
			#ifdef _DEBUG
			bool displayWarning = false;
			for(GameObject* go : gameObjectList){
				if(go != nullptr){
					//If there are undestroyed gameobjects in memory here then we're not unloading objects properly
					//Unload the objects and then alert the user
					displayWarning = true;
					go->Destroy();
					delete go;
					go = nullptr;
				}
			}

			if(displayWarning){
				Debug::LogWarning("You might have a memory leak in your scene! Do you cleanup your GameObjects in the Destroy function?", __FILE__, __LINE__);
			}

			gameObjectList.clear();
			gameObjectList.shrink_to_fit();
			#endif //_DEBUG
		}

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		void Update(){
			//Create any objects that are set to be created
			while(!createQueue.empty()){
				GameObject* go = createQueue.front();
				createQueue.pop();

				if(go->Initialize() == false){
					Debug::LogError("Could not create GameObject!", __FILE__, __LINE__);
					//GameManager::Stop();
				}

				gameObjectList.push_back(go);
			}

			//Destroy any objects that are set to be destroyed
			while(!destroyQueue.empty()){
				GameObject* go = destroyQueue.front();
				destroyQueue.pop();

				go->Destroy();
				delete go;
				gameObjectList.erase(std::remove(gameObjectList.begin(), gameObjectList.end(), go), gameObjectList.end());
			}
		}

		template <class T> T* CreateObject(const Vector3& pos_ = Vector3(), const Euler& rot_ = Euler(), const Vector3& scale_ = Vector3(1.0f, 1.0f, 1.0f)){
			static_assert(std::is_base_of<GameObject, T>::value, "T must inherit from GameObject");
			return CreateObject<T>(nullptr, pos_, rot_, scale_);
		}

		template <class T> T* CreateObject(Transform* parent_, const Vector3& pos_ = Vector3(), const Euler& rot_ = Euler(), const Vector3& scale_ = Vector3(1.0f, 1.0f, 1.0f)){
			static_assert(std::is_base_of<GameObject, T>::value, "T must inherit from GameObject");

			T* t = new T();
			t->GetTransform()->SetParent(parent_);
			t->GetTransform()->SetPosition(pos_);
			t->GetTransform()->SetRotation(rot_);
			t->GetTransform()->SetScale(scale_);

			createQueue.push(t);
			return t;
		}

		void DestroyObject(GameObject* go_){
			destroyQueue.push(go_);
		}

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

		std::vector<GameObject*> gameObjectList;
		Sky* sky;

	private:
		std::queue<GameObject*> createQueue;
		std::queue<GameObject*> destroyQueue;
	};
}

#endif //!SCENE_H