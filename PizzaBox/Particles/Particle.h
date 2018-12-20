#ifndef PARTICLE_H
#define PARTICLE_H

#include "../Math/Vector.h"
#include "../Math/Quaternion.h"
namespace PizzaBox {
	class Particle {
	public:
		Particle(Vector3 position_, Vector3 velocity_, float gravityEffect_, float lifeTime_, float rotation_, float scale_);
		~Particle();

		inline Vector3 GetPosition() const { return position; }
		inline float GetRotation() const { return rotation; }
		inline float GetScale() const { return scale; }
		inline Matrix4 GetModel() const { return modelMatrix; }

		bool Update(float deltaTime);
	private:
		float lifeTime, gravityEffect, rotation, scale;
		Vector3 position, velocity; 
		double elapsedTime;
		Matrix4 modelMatrix;
	};
}
#endif //!PARTICLE_H