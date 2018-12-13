#include "ParticleSystem.h"
#include "../Tools/Debug.h"
using namespace PizzaBox;

ParticleSystem::ParticleSystem() : Component() {

}


ParticleSystem::~ParticleSystem() {

}

bool ParticleSystem::Initialize(GameObject* go_) {
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;
	 
	//RenderEngine::RegisterMeshRender(this);
	return true;
}

void ParticleSystem::Destroy() {
	//RenderEngine::UnregisterMeshRender(this);
	  
	gameObject = nullptr;
}

void ParticleSystem::Render() {

}

void ParticleSystem::CreateParticle() {

}

void ParticleSystem::DecayParticle() {

}

void ParticleSystem::UpdateParicles() {

}
