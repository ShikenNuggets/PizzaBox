#ifndef TESTING_H
#define TESTING_H

#include <Script/Script.h>

namespace GamePackage {
	class Testing : public PizzaBox::Script {
		void Update(const float deltaTime_) override;
	};
}
#endif //!TESTING_H