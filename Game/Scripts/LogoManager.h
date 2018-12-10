#ifndef LOGO_MANAGER_H
#define LOGO_MANAGER_H

#include <Script/Script.h>
#include <Graphics/UI/ImageUI.h>
namespace GamePackage {
	class LogoManager : public PizzaBox::Script {
	public:
		float currentTime, endTime, waitTime, transparency;
		PizzaBox::ImageUI* imgPtr;

		LogoManager(PizzaBox::ImageUI* imgPtr_, float endTime_ = 20.0f, float waitTime_ = 2.0f);

		void OnStart() override;
		void Update(const float deltaTime_) override;
		void OnDestroy() override;
	}; 
} 
#endif //!LOGO_MANAGER_H