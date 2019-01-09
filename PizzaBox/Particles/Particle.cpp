#include "Particle.h"

#include "../Core/Time.h"
#include "../Math/Math.h"
#include "../Physics/PhysicsEngine.h"

using namespace PizzaBox;

Particle::Particle(ParticleTexture* texture_, const Vector3& position_, const Vector3& velocity_, float gravityEffect_, float lifeTime_, float rotation_, float scale_) : 
	elapsedTime(0.0f), texture(texture_), position(position_), velocity(velocity_), gravityEffect(gravityEffect_), lifeTime(lifeTime_), rotation(rotation_), scale(scale_), 
	blend(0.0f){
	Matrix4 positionMatrix = Matrix4::Translate(position);
	Matrix4 rotationMatrix = Matrix4::Rotate(rotation, Vector3(0.0f, 0.0f, 1.0f));
	Matrix4 scaleMatrix = Matrix4::Scale(Vector3(scale, scale, scale));

	modelMatrix = (positionMatrix * (rotationMatrix * scaleMatrix));
}
 
Particle::~Particle(){
}

bool Particle::Update(float deltaTime){
	velocity.y += PhysicsEngine::gravity.y * gravityEffect * deltaTime; //Gravity is a change in seconds
	position += (velocity * deltaTime) + 0.5f * PhysicsEngine::gravity * Math::Pow(deltaTime, 2); 

	Matrix4 positionMatrix = Matrix4::Translate(position);
	Matrix4 rotationMatrix = Matrix4::Rotate(rotation, Vector3(0.0f, 0.0f, 1.0f));
	Matrix4 scaleMatrix = Matrix4::Scale(Vector3(scale, scale, scale));

	modelMatrix = (positionMatrix * (rotationMatrix * scaleMatrix));

	UpdateTexture();

	elapsedTime += deltaTime;
	return elapsedTime < lifeTime;
}

void Particle::UpdateTexture(){ 
	float lifeFactor = elapsedTime / lifeTime;
	int stageCount = texture->GetNumOfTexture() * texture->GetNumOfTexture();
	int atLasProgression = static_cast<int>(floor(lifeFactor * stageCount));
	int index1 = atLasProgression;
	int index2 = index1 < stageCount - 1 ? index1 + 1 : index1;
	blend = static_cast<float>(atLasProgression % 1); 
	SetTexOffset(texOffset1, index1);
	SetTexOffset(texOffset2, index2);
}

void Particle::SetTexOffset(Vector2& offset, int index){
	int column = index % texture->GetNumOfTexture();
	int row = index / texture->GetNumOfTexture();
	float newX = static_cast<float>(column) / static_cast<float>(texture->GetNumOfTexture());
	float newY = static_cast<float>(row) / static_cast<float>(texture->GetNumOfTexture());
	offset.x = newX;
	offset.y = newY;
}

void Particle::VelocityOverTime(Vector2 change) {
	velocity += change * Time::DeltaTime();
}

void Particle::RotationOverTime(float change) {
	rotation += change * Time::DeltaTime();
}

void Particle::SizeOverTime(float change) {
	scale += change * Time::DeltaTime();
}