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

		Matrix4 viewMatrix;
		std::vector<GameObject*> gameObjectList;
	};
}

#endif //!SCENE_H