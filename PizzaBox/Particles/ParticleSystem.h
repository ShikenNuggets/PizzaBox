#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H
 
#include <map>
#include <vector>

#include "Particle.h"
#include "ParticleTexture.h"
#include "../Graphics/Camera.h"
#include "../Graphics/Shader.h"
#include "../Graphics/LowLevel/Buffer.h"
#include "../Graphics/LowLevel/Uniform.h"
#include "../Graphics/LowLevel/VAO.h"
#include "../Object/Component.h"

namespace PizzaBox{
	class ParticleSystem : public Component{
	public:
		ParticleSystem(ParticleTexture* texture_, float pps_, float speed_, float gravity_, float life_, std::string shaderName_ = "baseParticleShader");
		~ParticleSystem();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(const Camera* camera_);
		void Update();

		inline Shader* GetShader() const { return shader; }
		inline std::string GetShaderName() const { return shaderName; }

		void GenerateParticle();
		void EmitParticle();
		void AddParticle(Particle* particle_);

	private:
		VAO vao;
		Buffer vbo;
		Uniform* projectionMatrixID, *viewMatrixID, *modelMatrixID, *texOffset1ID, *texOffset2ID, *blendID;
		std::string shaderName;
		Shader* shader; 
		
		//List of particles with given texture
		std::map<ParticleTexture*, std::vector<Particle*>> myParticles;
		//Particle Properties
			//pps : particle per second, speed : speed at which particles spawn
		float pps, speed, gravityComplient, lifeLength; 
		ParticleTexture* texture;
	};
}

#endif //!PARTICLE_SYSTEM_H