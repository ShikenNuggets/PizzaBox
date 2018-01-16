#ifndef TESTING_H
#define TESTING_H

#include "../../Engine/Script/Script.h"

namespace GamePackage {
	class Testing : public Vault::Script {
		void Update(const float deltaTime_) override;
	};
}
#endif //!TESTING_H