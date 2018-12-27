#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H
 
#include <vector>
#include "../Graphics/LowLevel/VAO.h"
#include "../Graphics/LowLevel/Buffer.h"
#include "../Object/Component.h"  
#include "Particle.h"
#include "../Graphics/LowLevel/Uniform.h"
#include "../Graphics/Camera.h"
#include "../Graphics/Shader.h"
#include "ParticleTexture.h"
#include <map>
namespace PizzaBox {
	class ParticleSystem : public Component {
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
		// General properties  
		VAO vao;
		Buffer vbo;
		Uniform* projectionMatrixID, *viewMatrixID, *modelMatrixID, *texOffset1ID, *texOffset2ID, *blendID;
		std::string shaderName;
		Shader* shader; 
		float vertices[18] = {     
			// Left bottom triangle
			-0.5f, 0.5f, 0.0f,
			-0.5f, -0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f,
			// Right top triangle
			 0.5f, -0.5f, 0.0f,
			 0.5f, 0.5f, 0.0f,
			-0.5f, 0.5f, 0.0f
		};
		// List of particles with given texture
		std::map<ParticleTexture*, std::vector<Particle*>> myParticles;
		// Particle Properties
			// pps : particle per second, speed : speed at which particles spawn
		float pps, speed, gravityComplient, lifeLength; 
		ParticleTexture* texture;
	};
}
#endif //!PARTICLE_SYSTEM_H