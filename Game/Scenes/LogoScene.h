#ifndef LOGO_SCENE_H
#define LOGO_SCENE_H

#include <Core/Scene.h>

namespace GamePackage {
	class LogoScene : public PizzaBox::Scene {
	public:
		LogoScene();
		~LogoScene();

		bool Initialize();
		void Destroy();
	}; 
} 
#endif //!LOGO_SCENE_H