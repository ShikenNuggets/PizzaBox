#ifndef GAME_H
#define GAME_H

#include "../Engine/GameInterface.h"

namespace SpaceGame{
	class Game : public Vault::GameInterface{
	public:
		Game(std::string name_);
		~Game();

		bool Initialize();
		void Destroy();
	};
}

#endif //!GAME_H