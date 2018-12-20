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

namespace PizzaBox {
	class ParticleSystem : public Component {
	public:
		ParticleSystem(float pps_, float speed_, float gravity_, float life_, std::string shaderName_ = "baseParticleShader");
		~ParticleSystem();

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(const Camera* camera_);
		void Update();

		inline Shader* GetShader() const { return shader; }
		inline std::string GetShaderName() const { return shaderName; }

		void GenerateParticle();
		void EmitParticle();
	private:
		// General properties 
		std::vector<Particle*> myParticles;
		VAO vao;
		Buffer vbo;
		Uniform* projectionMatrixID, *viewMatrixID, *modelMatrixID;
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
		// Particle Properties
		float pps, speed, gravityComplient, lifeLength;
	};
}
#endif //!PARTICLE_SYSTEM_H