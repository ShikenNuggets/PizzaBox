#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "../Graphics/RenderEngine.h"
#include "Timer.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "../Audio/AudioManager.h"
#include "GameInterface.h"

//We can rename this namespace to whatever
//I just figured an actual name would be better than something generic like "Engine"
namespace Vault{
	class GameManager{
	public:
		static void Run(GameInterface* gameInterface_);
		static void Stop();
		static std::string Name();
	private:
		GameManager();
		~GameManager();
		static GameManager* instance;

		RenderEngine* renderEngine;
		InputManager* inputManager;
		SceneManager* sceneManager;
		AudioManager* audioManager;
		GameInterface* gameInterface;

		bool isRunning;
		std::string name;

		bool Initialize(GameInterface* gameInterface_);
		void Destroy();
		void RunGameLoop();
	};
}

#endif //!GAME_MANAGER_H