#ifndef SCENE_H
#define SCENE_H

#include "../Object/GameObject.h"

namespace Vault{
	class Scene{
	public:
		Scene() : gameObjectList(std::vector<GameObject*>()){}

		virtual ~Scene(){
			for(GameObject* go : gameObjectList){
				if(go != nullptr){
					go->Destroy();
					delete go;
					go = nullptr;
				}
			}

			gameObjectList.clear();
			gameObjectList.shrink_to_fit();
		}

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		std::vector<GameObject*> gameObjectList;
		//gameObjectList.push_back(new Vault::GameObject());
		//gameObjectList[0]->AddComponent(new Vault::Camera());
	};
}

#endif //!SCENE_H