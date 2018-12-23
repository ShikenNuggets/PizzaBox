#include "Particle.h"
#include "../Physics/PhysicsEngine.h"
#include "../Math/Math.h"
using namespace PizzaBox;

Particle::Particle(ParticleTexture* texture_, Vector3 position_, Vector3 velocity_, float gravityEffect_, float lifeTime_, float rotation_, float scale_) : elapsedTime(0),
texture(texture_), position(position_), velocity(velocity_), gravityEffect(gravityEffect_), lifeTime(lifeTime_), rotation(rotation_), scale(scale_), modelMatrix(Matrix4::Identity()){
	
}
 
Particle::~Particle() {

}

bool Particle::Update(float deltaTime) {
									//Gravity is a change in seconds
	velocity.y += PhysicsEngine::gravity.y * gravityEffect * deltaTime;
	position = position + (velocity * deltaTime) + 0.5f * PhysicsEngine::gravity * Math::Pow(deltaTime, 2);
	elapsedTime += deltaTime;

	Matrix4 positionMatrix = Matrix4::Translate(position);
	Matrix4 rotationMatrix = Matrix4::Rotate(rotation, Vector3(0.0f, 0.0f, 1.0f));
	Matrix4 scaleMatrix = Matrix4::Scale(Vector3(scale, scale, scale));

	modelMatrix = (positionMatrix * (rotationMatrix * scaleMatrix));

	return elapsedTime < lifeTime;
}
