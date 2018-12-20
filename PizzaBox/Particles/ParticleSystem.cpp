#include "ParticleSystem.h"
#include "../Tools/Debug.h"
#include "../Core/Time.h"
#include "../Object/GameObject.h"
#include "../Resource/ResourceManager.h"
#include "../Graphics/RenderEngine.h"
#include <iterator>
using namespace PizzaBox;

ParticleSystem::ParticleSystem(std::string shaderName_) : Component(), shaderName(shaderName_), vao(), vbo(GL_ARRAY_BUFFER) {
	projectionMatrixID = 0;
	viewMatrixID = 0;
	modelMatrixID = 0;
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

	vao.Bind();
	vbo.Bind(); 
	vbo.SetBufferData(sizeof(vertices), &vertices, GL_STREAM_DRAW);
	vao.SetupVertexAttribute(0, 3, 3 * sizeof(float), (GLvoid*)(0));
	vbo.Unbind();
	vao.Bind();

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
	for (Particle* p : myParticles) {
		delete p;
		p = nullptr;
	}
	myParticles.clear();
	myParticles.shrink_to_fit();

	gameObject = nullptr;
}

void ParticleSystem::Render(const Camera* camera_) { 
	glDepthMask(false);
	for (Particle* p : myParticles) {
		Matrix4 modelMatrix = Matrix4::Identity(); 
		modelMatrix = modelMatrix.Rotate(p->GetRotation(), Vector3(0.0f, 1.0f, 0.0f));
		modelMatrix = modelMatrix.Scale(Vector3(p->GetScale()));
		modelMatrix = modelMatrix.Translate(p->GetPosition());
		vao.Bind(); 
		shader->Use();
		shader->BindMatrix4(projectionMatrixID->id, camera_->GetProjectionMatrix());
		shader->BindMatrix4(viewMatrixID->id, camera_->GetViewMatrix());
		shader->BindMatrix4(modelMatrixID->id, modelMatrix);
		glDrawArrays(GL_TRIANGLES, 0, 6);
		vao.Unbind();
	}
	glDepthMask(true);
}

void ParticleSystem::CreateParticle() {			
	//								 (Position, Velocity, Gravity effect, Life time, Rotation, Scale)
	Vector3 position = gameObject->GetPosition();
	myParticles.push_back(new Particle(position, Vector3(0.0f, 30.0f, 0.0f), 1.0f, 10.0f, 0.0f, 0.001f));
}
  
void ParticleSystem::Update() { 
	for (Particle* p : myParticles) {
		bool stillAlive = p->Update(Time::DeltaTime());
		if (!stillAlive) {
			myParticles.erase(std::remove(myParticles.begin(), myParticles.end(), p), myParticles.end());
		}
	}
}
