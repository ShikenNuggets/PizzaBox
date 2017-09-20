#ifndef DEFAULTSCENE_H
#define DEFAULTSCENE_H

#include "../Engine/Core/Scene.h"

namespace GamePackage {
	class DefaultScene : public Vault::Scene {
	public:
		DefaultScene();
		~DefaultScene();

		bool Initialize();
		void Destroy();

	private:
	};
}

#endif //!DEFAULTSCENE_H
