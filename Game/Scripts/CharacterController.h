#ifndef CHARACTER_CONTROLLER_H
#define CHARACTER_CONTROLLER_H

#include "../../Engine/Script/Script.h"

namespace GamePackage{
	class CharacterController : public Vault::Script{
		void OnStart() override;
		void Update(float deltaTime_) override;
		void OnDestroy() override;
	};
}

#endif //!CHARACTER_CONTROLLER_H