#include "ParticleSystem.h"

#include <algorithm>

#include "../Core/Time.h"
#include "../Graphics/RenderEngine.h"
#include "../Object/GameObject.h"
#include "../Resource/ResourceManager.h"
#include "../Tools/Debug.h"
#include "../Tools/Random.h"

using namespace PizzaBox;

ParticleSystem::ParticleSystem(ParticleTexture* texture_, float pps_, float speed_, float gravity_, float life_, std::string shaderName_) : Component(), 
shaderName(shaderName_), shader(nullptr), vao(), vbo(GL_ARRAY_BUFFER), texture(texture_), pps(pps_), speed(speed_), gravityComplient(gravity_), lifeLength(life_), rotation(0.0f),
scale(1.0f), DirX(Vector2(-10.0f, 10.0f)), DirY(Vector2(10.0f, 30.0f)), DirZ(Vector2(-10.0f, 10.0f)), velocityChange(Vector2(0.0f, 0.0f)), sizeChange(0.0f), rotationChange(0.0f) {
	projectionMatrixID = nullptr;
	viewMatrixID = nullptr;
	modelMatrixID = nullptr;
	texOffset1ID = nullptr;
	texOffset2ID = nullptr;
	blendID = nullptr;
}

ParticleSystem::~ParticleSystem(){
}

bool ParticleSystem::Initialize(GameObject* go_){
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	projectionMatrixID = new Uniform(shader, "projection");
	viewMatrixID = new Uniform(shader, "viewMatrix");
	modelMatrixID = new Uniform(shader, "modelMatrix"); 
	texOffset1ID = new Uniform(shader, "texOffset1");
	texOffset2ID = new Uniform(shader, "texOffset2");
	blendID = new Uniform(shader, "texCoordInfo");

	const float vertices[18] = {
		// Left bottom triangle
		-0.5f, 0.5f, 0.0f,
		-0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		// Right top triangle
		0.5f, -0.5f, 0.0f,
		0.5f, 0.5f, 0.0f,
		-0.5f, 0.5f, 0.0f
	};

	vao.Bind();
	vbo.Bind(); 
	vbo.SetBufferData(sizeof(vertices), &vertices, GL_STREAM_DRAW);
	vao.SetupVertexAttribute(0, 3, 3 * sizeof(float), (GLvoid*)(0));
	vbo.Unbind();
	vao.Bind();

	myParticles.clear(); 

	RenderEngine::RegisterParticleSystem(this);
	return true;
}

void ParticleSystem::Destroy(){
	RenderEngine::UnregisterParticleSystem(this);

	if(projectionMatrixID != nullptr){
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	}

	if(viewMatrixID != nullptr){
		delete viewMatrixID;
		viewMatrixID = nullptr;
	}

	if(modelMatrixID != nullptr){
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}

	if(texOffset1ID != nullptr){
		delete texOffset1ID;
		texOffset1ID = nullptr;
	}

	if(texOffset2ID != nullptr){
		delete texOffset2ID;
		texOffset2ID = nullptr;
	}

	if(blendID != nullptr){
		delete blendID;
		blendID = nullptr;
	}

	
	for(auto& p : myParticles){
		delete p;
		p = nullptr;
	}  
	myParticles.clear();
	myParticles.shrink_to_fit();

	gameObject = nullptr;
}

void ParticleSystem::Render(const Camera* camera_){ 
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	glDepthMask(false); 
	glDisable(GL_CULL_FACE);

	vao.Bind();
	shader->Use();
	shader->BindTexture(GL_TEXTURE0, texture->GetTexture());
	for(const auto& p : myParticles){
		shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
		shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
			
		shader->BindVector2(texOffset1ID->id, p->GetTexOffset1());
		shader->BindVector2(texOffset2ID->id, p->GetTexOffset2());
		Vector2 blendInfo = Vector2(static_cast<float>(texture->GetNumOfTexture()), p->GetBlend());
		shader->BindVector2(blendID->id, blendInfo);

		Matrix4 modelMatrix = p->GetModel();
		modelMatrix *= camera_->GetGameObject()->GetRotation().ToMatrix4();

		shader->BindMatrix4(modelMatrixID->id, modelMatrix);
		glDrawArrays(GL_TRIANGLES, 0, 6);
	}
	
	vao.Unbind(); 
	glEnable(GL_CULL_FACE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(true);
}

void ParticleSystem::GenerateParticle(){
	/*int particlesToGenerate = static_cast<int>(pps * Time::DeltaTime());
	for(int i = 0; i < particlesToGenerate; i++){
		EmitParticle();
	}*/
	float timer = pps;
	float spawnInterval = 1.0f; //Spawn a particle every second

	//In particle system update
	timer += Time::DeltaTime();
	while (timer >= spawnInterval) {
		//Spawn particle
		EmitParticle();
		timer -= spawnInterval;
	}
}

void ParticleSystem::EmitParticle(){ 
	float dirX = Random::Range(DirX.x, DirX.y);
	float dirY = Random::Range(DirY.x, DirY.y);
	float dirZ = Random::Range(DirZ.x, DirZ.y);
	Vector3 velocity = Vector3(dirX, dirY, dirZ);
	velocity.Normalize();
	velocity *= speed;
	//						(Texture, Position, Velocity, Gravity effect, Life time, Rotation, Scale)
	myParticles.push_back(new Particle(texture, gameObject->GetPosition(), velocity, gravityComplient, lifeLength, rotation, scale));
}

void ParticleSystem::Update(){
	GenerateParticle();

	for(auto& p : myParticles){
		bool stillAlive = p->Update(Time::DeltaTime());
		p->VelocityOverTime(velocityChange);
		p->RotationOverTime(rotationChange);
		p->SizeOverTime(sizeChange);
		if(!stillAlive){
			delete p;
			p = nullptr;
		} 
	}

	myParticles.erase(std::remove(myParticles.begin(), myParticles.end(), nullptr), myParticles.end());
}

