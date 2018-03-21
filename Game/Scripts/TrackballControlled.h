#ifndef TRACKBALL_CONTROLLED_H
#define TRACKBALL_CONTROLLED_H

#include "../../Engine/Core/ScreenCoordinate.h"
#include "../../Engine/Script/Script.h"
#include "../../Engine/Input/Trackball.h"

namespace GamePackage{
	class TrackballControlled : public Vault::Script{
	public:
		TrackballControlled();
		~TrackballControlled();

		void OnStart() override;
		void Update(const float deltaTime) override;
		void OnDestroy() override;
	private:
		bool isActive = false;
		Vault::Trackball* trackball;
		Vault::ScreenCoordinate screenSize;
		Vault::ScreenCoordinate lastMousePos;
	};
}

#endif //!TRACKBALL_CONTROLLED_H