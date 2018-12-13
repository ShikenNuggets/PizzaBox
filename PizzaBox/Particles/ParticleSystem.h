#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H
 
#include "../Object/Component.h" 

namespace PizzaBox {
	class ParticleSystem : public Component {
	public:
		ParticleSystem();
		~ParticleSystem();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render();
	private:
		void CreateParticle();
		void DecayParticle();
		void UpdateParicles();
	};
}
#endif //!PARTICLE_SYSTEM_H