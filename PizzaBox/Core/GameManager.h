#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "../Tools/Debug.h"
#include "../Graphics/RenderEngine.h"
#include "../Graphics/Text/FontEngine.h"
#include "../Input/InputManager.h"
#include "SceneManager.h"
#include "../Resource/ResourceManager.h"
#include "../Audio/AudioManager.h"
#include "../Physics/PhysicsEngine.h"
#include "../Script/ScriptManager.h"
#include "GameInterface.h"

//We can rename this namespace to whatever
//I just figured an actual name would be better than something generic like "Engine"
namespace PizzaBox{
	class GameManager{
	public:
		static void Run(GameInterface* gameInterface_);
		static void Stop();
		static std::string Name();

		static constexpr unsigned int version = 2019'01'30;

	private:
		GameManager();
		~GameManager();

		GameManager(const GameManager&) = delete;
		GameManager(GameManager&&) = delete;
		GameManager& operator=(const GameManager&) = delete;
		GameManager& operator=(GameManager&&) = delete;

		static GameManager* instance;

		GameInterface* gameInterface;
		bool isRunning;

		bool Initialize(GameInterface* gameInterface_);
		void Destroy();
		void RunGameLoop();
	};
}

#endif //!GAME_MANAGER_H