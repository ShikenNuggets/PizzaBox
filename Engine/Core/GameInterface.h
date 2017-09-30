#ifndef GAME_INTERFACE_H
#define GAME_INTERFACE_H

#include <string>
#include "../GameObject.h"

namespace Vault{
	class GameInterface{
	public:
		GameInterface(const std::string name_) : name(name_){};
		virtual ~GameInterface(){};

		std::string name;

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		//These don't seem to be needed
		//virtual void Input(){}
		//virtual void Update(float deltaTime_){}
	};
}

#endif //!GAME_INTERFACE_H