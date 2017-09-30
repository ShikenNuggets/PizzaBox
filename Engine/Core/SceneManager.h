#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include <vector>

#include "Scene.h"

namespace Vault{
	class SceneManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void AddScene(Scene* newScene_);
		static void LoadScene(const int sceneIndex_);
		static Scene* CurrentScene();
	private:
		static std::vector<Scene*> sceneList;
		static int currentSceneIndex;
	};
}

#endif //!SCENE_MANAGER_H