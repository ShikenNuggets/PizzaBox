#ifndef GAME_H
#define GAME_H

#include "../Engine/Core/GameInterface.h"

//I just made the namespace SpaceGame as an example, you can name it whatever is appropriate for your game
namespace GamePackage{
	class Game : public Vault::GameInterface{
	public:
		Game(std::string name_);
		~Game();

		bool Initialize();
		void Destroy();

		void Input();
		void Update(float deltaTime_);
		void Render();
	};
}

#endif //!GAME_H