#include "Shadows.h"
#include "../Camera.h"
#include "../Models/MeshRender.h"
#include "../Shader.h"
#include "../../Resource/ResourceManager.h"
#include "Math/Math.h"
using namespace PizzaBox;

Shadows::Shadows(std::string depthShaderName_, std::string shadowShaderName_) : depthShaderName(depthShaderName_), shadowShaderName(shadowShaderName_){
	modelMatrixID = nullptr;
	lightSpaceMatrixID = nullptr;
} 

Shadows::~Shadows() {

}

bool Shadows::Initialize() {
	fbo = new ShadowFBO(ScreenCoordinate(1024, 1024));
	if (fbo->Initialize() == false) {
		Debug::LogError("Shadow Fbo failed to init");
		return false;
	}
	 
	depthShader = ResourceManager::LoadResource<Shader>(depthShaderName);
	if (depthShader == nullptr) {
		Debug::LogError("Shadow shader not found");
		return false;
	}
	// depth Shader uniforms
	lightSpaceMatrixID = new Uniform(depthShader, "lightSpaceMatrix");
	modelMatrixID = new Uniform(depthShader, "model");

	/*shadowShader = ResourceManager::LoadResource<Shader>(shadowShaderName);
	if (shadowShader == nullptr) {
		Debug::LogError("Shadow shader not found");
		return false;
	}*/
	return true;
}

void Shadows::Destroy() {
	if (depthShader != nullptr) {
		ResourceManager::UnloadResource(depthShaderName);
		depthShader = nullptr;
	}
	// depth Shader uniforms
	if (lightSpaceMatrixID != nullptr) {
		delete lightSpaceMatrixID;
		lightSpaceMatrixID = nullptr;
	} 
	if (modelMatrixID != nullptr) {
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}
	/*if (shadowShader != nullptr) {
		ResourceManager::UnloadResource(shadowShaderName);
		shadowShader = nullptr;
	}*/
	if (fbo != nullptr) {
		fbo->Destroy();
		delete fbo;
		fbo = nullptr;
	}
}

GLuint Shadows::Render(std::vector<Camera*> cams, std::vector<MeshRender*> mrs, GLuint texture) {
	fbo->Bind(); 
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_plane, far_plane);
	//lightView = glm::lookAt(lightPos, glm::vec3(0.0f), glm::vec3(0.0, 1.0, 0.0));
	//Matrix4 lightSpaceMatrix = lightProjection * lightView; 
	Matrix4 lightProjection;
	//lightProjection = Matrix4::Orthographic(-20.0, 20.0f, -20.0f, 20.0f, 1.0f, 7.5f);
	lightProjection = cams[0]->GetOrthographic();
	Matrix4 lightView = Matrix4::LookAt(Vector3(-5.0f, 5.0f, -30.0f), Vector3(), Vector3(0.0, 1.0, 0.0));
	Matrix4 lightSpaceMatrix = lightProjection * lightView;

	for (Camera* cam : cams) {
		glViewport(0, 0, 1024, 1024);
		for (MeshRender* mr : mrs) { 
			depthShader->Use(); 
			depthShader->BindMatrix4(lightSpaceMatrixID->id, lightSpaceMatrix);
			for (Mesh* mesh : mr->GetModel()->meshList) {
				depthShader->BindMatrix4(modelMatrixID->id, mr->GetGameObject()->GetTransform()->GetTransformation());
				mesh->Render(); 
			}
		}
	} 
	fbo->Unbind();

	return fbo->GetDepthMap();
	return texture;
}