#include "Particle.h"
#include "../Physics/PhysicsEngine.h"
#include "../Math/Math.h"
using namespace PizzaBox;

Particle::Particle(Vector3 position_, Vector3 velocity_, float gravityEffect_, float lifeTime_, float rotation_, float scale_) : elapsedTime(0), 
position(position_), velocity(velocity_), gravityEffect(gravityEffect_), lifeTime(lifeTime_), rotation(rotation_), scale(scale_) {
	
}
 
Particle::~Particle() {

}

bool Particle::Update(float deltaTime) {
									//Gravity is a change in seconds
	velocity.y += PhysicsEngine::gravity.y * gravityEffect * deltaTime;
	position = position + (velocity * deltaTime) + 0.5f * PhysicsEngine::gravity * Math::Pow(deltaTime, 2);
	elapsedTime += deltaTime;

	return elapsedTime < lifeTime;
}
