#pragma once
#include <Script/Script.h>
#include <Graphics/Effects/GrassSimulation.h>
namespace GamePackage {
	class GrassScript : public PizzaBox::Script
	{
	public:
		GrassScript(PizzaBox::GrassSimulation* simulation_);
		void OnStart() override;
		void Update(const float deltaTime_) override;
		void OnDestroy() override;
		void SetGrassSimulation(PizzaBox::GrassSimulation* simulation_);
		PizzaBox::GrassSimulation* simulation;
		~GrassScript();
	};
}
