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
				Debug::LogWarning("You might have a memory leak in your scene! Do you cleanup your GameObjects in the Destroy function?");
			}

			gameObjectList.clear();
			gameObjectList.shrink_to_fit();
			#endif //_DEBUG
		}

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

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

		//gameObjectList.push_back(new Vault::GameObject());
		//gameObjectList[gameObjectList.size() - 1]->AddComponent(new Vault::Camera());
	};
}

#endif //!SCENE_H