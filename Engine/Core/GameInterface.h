#ifndef GAME_INTERFACE_H
#define GAME_INTERFACE_H

#include <string>
#include "../Object/GameObject.h"


namespace Vault{
	class GameInterface{
	private:
		GameObject root;
	public:
		GameInterface(std::string name_) : name(name_){};
		virtual ~GameInterface(){};

		std::string name;

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Input() {
			root.Input();
		}
		virtual void Update(float deltaTime_) {
			root.Update(deltaTime_);
		}
		GameObject GetRootObject() {
			return root;
		}
	};
}

#endif //!GAME_INTERFACE_H