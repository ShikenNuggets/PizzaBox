#include "ParticleSystem.h"
#include "../Tools/Debug.h"
#include "../Core/Time.h"
#include "../Object/GameObject.h"
#include "../Resource/ResourceManager.h"
#include "../Graphics/RenderEngine.h"
#include "../Tools/Random.h"
#include <algorithm>
using namespace PizzaBox;

ParticleSystem::ParticleSystem(ParticleTexture* texture_, float pps_, float speed_, float gravity_, float life_, std::string shaderName_) : Component(), shaderName(shaderName_), vao(), vbo(GL_ARRAY_BUFFER),
texture(texture_), pps(pps_), speed(speed_), gravityComplient(gravity_), lifeLength(life_){
	projectionMatrixID = 0;
	viewMatrixID = 0;
	modelMatrixID = 0; 
	texOffset1ID = 0;
	texOffset2ID = 0; 
	blendID = 0;
}


ParticleSystem::~ParticleSystem() {

}

bool ParticleSystem::Initialize(GameObject* go_) {
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if (shader == nullptr) {
		Debug::LogError(shaderName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	projectionMatrixID = new Uniform(shader, "projection");
	viewMatrixID = new Uniform(shader, "viewMatrix");
	modelMatrixID = new Uniform(shader, "modelMatrix"); 
	texOffset1ID = new Uniform(shader, "texOffset1");
	texOffset2ID = new Uniform(shader, "texOffset2");
	blendID = new Uniform(shader, "texCoordInfo");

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

void ParticleSystem::Destroy() {
	RenderEngine::UnregisterParticleSystem(this);

	if (projectionMatrixID != nullptr) {
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	}
	if (viewMatrixID != nullptr) {
		delete viewMatrixID;
		viewMatrixID = nullptr;
	}
	if (modelMatrixID != nullptr) {
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}
	if (texOffset1ID != nullptr) {
		delete texOffset1ID;
		texOffset1ID = nullptr;
	}
	if (texOffset2ID != nullptr) {
		delete texOffset2ID;
		texOffset2ID = nullptr;
	}
	if (blendID != nullptr) {
		delete blendID;
		blendID = nullptr;
	}
	for (std::map<ParticleTexture*, std::vector<Particle*>>::iterator it = myParticles.begin(); it != myParticles.end(); it++) {
		for (Particle* p : it->second) {
			delete p;
			p = nullptr;
		} 
	}
	myParticles.clear();

	gameObject = nullptr;
}

void ParticleSystem::Render(const Camera* camera_) { 
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	glDepthMask(false); 
	glDisable(GL_CULL_FACE);
	vao.Bind();
	for (std::map<ParticleTexture*, std::vector<Particle*>>::iterator it = myParticles.begin(); it != myParticles.end(); it++) {
		shader->Use();
		shader->BindTexture(GL_TEXTURE0, it->first->GetTexture());
		for (Particle* p : it->second) { 
			shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
			shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
			
			shader->BindVector2(texOffset1ID->id, p->GetTexOffset1());
			shader->BindVector2(texOffset2ID->id, p->GetTexOffset2());
			Vector2 blendInfo = Vector2(it->first->GetNumOfTexture(), p->GetBlend());
			shader->BindVector2(blendID->id, blendInfo);

			Matrix4 modelMatrix = p->GetModel();
			modelMatrix *= camera_->GetGameObject()->GetRotation().ToMatrix4();

			shader->BindMatrix4(modelMatrixID->id, modelMatrix);
			glDrawArrays(GL_TRIANGLES, 0, 6);
		}
	} 
	vao.Unbind(); 
	glEnable(GL_CULL_FACE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(true);
}

void ParticleSystem::GenerateParticle() {
	float delta = Time::DeltaTime();
	float particleToCreate = pps * delta;
	int count = static_cast<int>(particleToCreate);
	for (int i = 0; i < count; i++) {
		EmitParticle();
	}
}

void ParticleSystem::EmitParticle() { 
	float dirX = Random::Range(-10.0f, 10.0f);
	float dirY = Random::Range(10.0f, 30.0f);
	float dirZ = Random::Range(-10.0f, 10.0f);
	Vector3 velocity = Vector3(dirX, dirY, dirZ);
	velocity.Normalize();
	velocity *= speed;
	//						(Texture, Position, Velocity, Gravity effect, Life time, Rotation, Scale)
	AddParticle(new Particle(texture, gameObject->GetPosition(), velocity, gravityComplient, lifeLength, 45.0f, 1.0f));
}

void ParticleSystem::Update() { 
	for (std::map<ParticleTexture*, std::vector<Particle*>>::iterator it = myParticles.begin(); it != myParticles.end(); it++) {
		for (Particle* p : it->second) {
			bool stillAlive = p->Update(Time::DeltaTime());
			if (!stillAlive) {
				it->second.erase(std::remove(it->second.begin(), it->second.end(), p), it->second.end());
				if (it->second.empty()) {
					myParticles.erase(it);
				}
			}
		}
	}
	
	GenerateParticle();
}

void ParticleSystem::AddParticle(Particle* particle_) {
	auto search = myParticles.find(particle_->GetTexture());
	
	if (search == myParticles.end()) {
		//If there isn't a element with this particle's texture in the map then create one
		std::vector<Particle*> particles; 
		particles.push_back(particle_);
		myParticles.insert(std::make_pair(particle_->GetTexture(), particles));
		return;
	}
	search->second.push_back(particle_);
}