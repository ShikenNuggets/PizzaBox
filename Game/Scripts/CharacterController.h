#ifndef CHARACTER_CONTROLLER_H
#define CHARACTER_CONTROLLER_H

#include "../../Engine/Script/Script.h"

namespace GamePackage{
	class CharacterController : public Vault::Script {
		void Update(float deltaTime_) override;
	};
}

#endif //!CHARACTER_CONTROLLER_H