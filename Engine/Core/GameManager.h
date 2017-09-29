#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "Window.h"
#include "Timer.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "../Audio/AudioManager.h"
#include "GameInterface.h"
	//includes the other engines
#include "../Graphics/RenderEngine.h"
#include "../Physic/PhysicEngine.h"

//We can rename this namespace to whatever, I just figured an actual name would be better than "Engine"
namespace Vault{
	class GameManager{
	public:
		GameManager();
		~GameManager();
		bool Initialize(GameInterface* gameInterface_);
		void Destroy();
		void Run();
	private:
		Window* window;
		InputManager* inputManager;
		SceneManager* sceneManager;
		AudioManager* audioManager;
		GameInterface* gameInterface;
		RenderEngine* renderEngine;
		PhysicEngine* physicEngine;
		bool isRunning;
	};
}

#endif //!GAME_MANAGER_H