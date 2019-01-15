#include "GrassScript.h"

#include <Tools/Debug.h>
using namespace GamePackage;
GrassScript::GrassScript(PizzaBox::GrassSimulation* simulation_)
{
	simulation = simulation_;

}
GrassScript::~GrassScript()
{
}

void GrassScript::OnStart() {
	Script::OnStart();
	
	if (simulation != nullptr) {
		simulation->Initialize(gameObject);
		simulation->GenerateField();
	}
	else if (simulation == nullptr) {

		PizzaBox::Debug::Log("Null Sim");
	}
}
void GrassScript::Update(const float deltaTime_) {
	
}
void GrassScript::OnDestroy(){
	if (simulation != nullptr) {
		simulation->Destroy();
		delete simulation;
		simulation = nullptr;

	}
}

void GrassScript::SetGrassSimulation(PizzaBox::GrassSimulation* simulation_)
{
	simulation = simulation_;

	simulation->GenerateField();
}