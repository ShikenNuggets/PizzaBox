#ifndef GAME_INTERFACE_H
#define GAME_INTERFACE_H

#include <string>

namespace Vault{
	class GameInterface{
	public:
		GameInterface(std::string name_) : name(name_){};
		virtual ~GameInterface(){};

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;
	private:
		std::string name;
	};
}

#endif //!GAME_INTERFACE_H