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

		inline void SetVelocityChange(Vector2 change) { velocityChange = change; }
		inline void SetRotationChange(float change) { rotationChange = change; }
		inline void SetSizeChange(float change) { sizeChange = change; }
		inline void SetPPS(float particlesPerSecond) { pps = particlesPerSecond; }
		inline void SetSpawnRate(float speed_) { speed = speed_; }
		inline void SetGravityEffect(float gc) { gravityComplient = gc; } 
		inline void SetLifeSpan(float time) { lifeLength = time; }
		inline void SetRotation(float angle) { rotation = angle; }
		inline void SetScale(float scale_) { scale = scale_; }
		inline void SetXMinMax(Vector2 dir) { DirX = dir; }
		inline void SetYMinMax(Vector2 dir) { DirY = dir; }
		inline void SetZMinMax(Vector2 dir) { DirZ = dir; }

		inline Shader* GetShader() const { return shader; }
		inline std::string GetShaderName() const { return shaderName; } 
	private:
		VAO vao;
		Buffer vbo;
		Uniform* projectionMatrixID, *viewMatrixID, *modelMatrixID, *texOffset1ID, *texOffset2ID, *blendID;
		std::string shaderName;
		Shader* shader;  
		//List of particles with given texture
		 std::vector<Particle*> myParticles;
		//Particle Properties
			//pps : particle per second, speed : speed at which particles spawn
		float pps, speed, gravityComplient, lifeLength, rotation, scale; 
			//Random Direction min max;
		Vector2 DirX, DirY, DirZ;
		ParticleTexture* texture;
		// OverTime values
		Vector2 velocityChange;
		float sizeChange, rotationChange;

		void GenerateParticle();
		void EmitParticle(); 
	};
}

#endif //!PARTICLE_SYSTEM_H