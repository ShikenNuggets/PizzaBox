#ifndef GAME_INTERFACE_H
#define GAME_INTERFACE_H

#include <string>
#include "../Object/GameObject.h"


namespace Vault{
	class GameInterface{
	private:
		
	public:
		GameInterface(std::string name_) : name(name_){};
		virtual ~GameInterface(){};

		std::string name;

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Input() = 0;
		virtual void Update(float deltaTime_) = 0;
	};
}

#endif //!GAME_INTERFACE_H