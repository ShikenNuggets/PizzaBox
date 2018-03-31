#include "SolarSystem.h"

#include <Physic/Rigidbody.h>
#include <Object/GameObject.h>

using namespace GamePackage;

void SolarSystem::OnStart() {
	Script::OnStart();
}

void SolarSystem::Update(const float deltaTime_) {

	ApplyGravity(deltaTime_);
}


void SolarSystem::OnDestroy() {
}

void SolarSystem::ApplyGravity(const float deltaTime_) {
	for (int i = 0; i < planets.size(); i++) {
		//apply gravity
		if (deltaTime_ > 0.0f) {
			PizzaBox::Vector3 Direction, Fg, Nv;
			double Distance, F;

			Direction = gameObject->GetTransform()->GetPosition() - planets[i]->GetTransform()->GetPosition();					//Direction
			Distance = sqrt(Direction.x * Direction.x + Direction.y * Direction.y + Direction.z * Direction.z);					//Distance(r)

			if (Distance > 1 || Distance < 0) {
					//Normailized vector
				Nv = Direction / Distance;																						
					//Fgravity
				F = (1 * gameObject->GetComponent<PizzaBox::Rigidbody>()->GetMass() * planets[i]->GetComponent<PizzaBox::Rigidbody>()->GetMass()) / (Distance * Distance);	
					//Fg = Force of gravity
				Fg = Nv * F;

				planets[i]->GetComponent<PizzaBox::Rigidbody>()->SetAcceleration(Fg / planets[i]->GetComponent<PizzaBox::Rigidbody>()->GetMass());
			}
		}
	}
}