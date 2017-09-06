#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include <vector>

#include "Scene.h"

namespace Vault{
	class SceneManager{
	public:
		SceneManager();
		~SceneManager();

		bool Initialize();
		void Destroy();
	private:
		std::vector<Scene*> sceneList;
	};
}

#endif //!SCENE_MANAGER_H