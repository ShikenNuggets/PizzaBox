#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "Window.h"
#include "InputManager.h"
#include "GameInterface.h"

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
		GameInterface* gameInterface;
		bool isRunning;
	};
}

#endif //!GAME_MANAGER_H