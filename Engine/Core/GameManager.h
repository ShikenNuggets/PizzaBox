#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "Window.h"
#include "Timer.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "../Audio/AudioManager.h"
#include "GameInterface.h"
#include "../Graphics/RenderEngine.h"

//We can rename this namespace to whatever
//I just figured an actual name would be better than "Engine"
namespace Vault{
	class GameManager{
	public:
		static void Run(GameInterface* gameInterface_);
		static std::string Name();
	private:
		GameManager();
		~GameManager();

		static GameManager* instance;
		static std::string name;

		InputManager* inputManager;
		SceneManager* sceneManager;
		AudioManager* audioManager;
		GameInterface* gameInterface;
		RenderEngine* renderEngine;
		bool isRunning;

		bool Initialize(GameInterface* gameInterface_);
		void Destroy();
		void RunGameLoop();
	};
}

#endif //!GAME_MANAGER_H