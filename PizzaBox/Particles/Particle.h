#ifndef PARTICLE_H
#define PARTICLE_H

#include "../Math/Vector.h"
#include "../Math/Quaternion.h"
namespace PizzaBox {
	class Particle {
	public:
		Particle();
		~Particle();
	private:
		float lifeTime;
		float mass;
		Vector3 Velocity, position, scale;
		Quaternion rotation;
	};
}
#endif //!PARTICLE_H