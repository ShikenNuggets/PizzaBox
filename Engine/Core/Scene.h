#ifndef SCENE_H
#define SCENE_H

#include "../Object/GameObject.h"

namespace Vault{
	class Scene{
	public:
		Scene() : gameObjectList(std::vector<GameObject*>()){}

		virtual ~Scene(){
			//This shouldn't be necessary but in Debug mode we'll do it anyway just to be safe and avoid memory leaks
			#ifdef _DEBUG
			for(GameObject* go : gameObjectList){
				if(go != nullptr){
					go->Destroy();
					delete go;
					go = nullptr;
				}
			}

			gameObjectList.clear();
			gameObjectList.shrink_to_fit();
			#endif // _DEBUG
		}

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		template <class T> T* GetComponentInScene(){
			T* component;

			for(GameObject* go : gameObjectList){
				component = go->GetComponent<T>();
				if(component != nullptr){
					return component;
				}

				component = go->GetComponentInChildren<T>();
				if(component != nullptr){
					return component;
				}
			}

			return nullptr;
		}

		template <class T> std::vector<T*> GetComponentsInScene(){
			std::vector<T*> tmp = std::vector<T*>();
			std::vector<T*> componentsInScene = std::vector<T*>();

			for(GameObject* go : gameObjectList){
				tmp = go->GetComponentsInFamily<T>();

				for(T* t : tmp){
					componentsInScene.push_back(t);
				}
			}

			return componentsInScene;
		}

		std::vector<GameObject*> gameObjectList;

		//gameObjectList.push_back(new Vault::GameObject());
		//gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::Camera());
	};
}

#endif //!SCENE_H