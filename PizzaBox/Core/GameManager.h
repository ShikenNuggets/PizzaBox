#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "GameInterface.h"
#include "Graphics/RenderEngine.h"

namespace PizzaBox{
	class GameManager{
	public:
		static void Run(GameInterface* gameInterface_);
		static void Stop();
		static std::string Name();

		static constexpr unsigned int version = 2019'04'16;

		GameManager(const GameManager&) = delete;
		GameManager(GameManager&&) = delete;
		GameManager& operator=(const GameManager&) = delete;
		GameManager& operator=(GameManager&&) = delete;

	private:
		GameManager(GameInterface* gameInterface_);
		~GameManager();

		static GameManager* instance;

		GameInterface* gameInterface;
		bool isRunning;

		void RunGameLoop();
	};
}

#endif //!GAME_MANAGER_H