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

		void AddScene(Scene* newScene_);
		void LoadScene(int sceneIndex_);
		Scene* CurrentScene();
	private:
		std::vector<Scene*> sceneList;
		int currentSceneIndex;
	};
}

#endif //!SCENE_MANAGER_H