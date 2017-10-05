#ifndef GAME_H
#define GAME_H

#include "../Engine/Core/GameInterface.h"

//You can name it whatever is appropriate for your game
namespace GamePackage{
	class Game : public Vault::GameInterface{
	public:
		Game(std::string name_);
		~Game();

		bool Initialize();
		void Destroy();
	};
}

#endif //!GAME_H