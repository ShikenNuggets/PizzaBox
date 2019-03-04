#include "Shadows.h"
#include "../Camera.h"
#include "../Models/MeshRender.h"
#include "../Shader.h"
#include "../Lighting/DirectionalLight.h"
#include "../../Resource/ResourceManager.h"
#include "Animation/AnimMeshRender.h"
#include "Math/Math.h"

using namespace PizzaBox;

Shadows::Shadows(std::string depthShaderName_) : depthShaderName(depthShaderName_){
	// Depth shader uniforms
	modelMatrixID = nullptr;
	lightSpaceMatrixID = nullptr;
} 

Shadows::~Shadows() {

}

bool Shadows::Initialize() {
	depthFBO = new ShadowFBO(ScreenCoordinate(1024, 1024));
	if (depthFBO->Initialize() == false) {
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

	return true;
}

void Shadows::Destroy() {
	// Clean up Depth Shader
	if (depthShader != nullptr) {
		ResourceManager::UnloadResource(depthShaderName);
		depthShader = nullptr;
	}
	// Depth Shader uniforms
	if (lightSpaceMatrixID != nullptr) {
		delete lightSpaceMatrixID;
		lightSpaceMatrixID = nullptr;
	} 
	if (modelMatrixID != nullptr) {
		delete modelMatrixID;
		modelMatrixID = nullptr;
	}
}

ShadowInfo* Shadows::Render(std::vector<Camera*> cams, std::vector<MeshRender*> mrs, std::vector<class AnimMeshRender*> amr, std::vector<DirectionalLight*> dirs) {
	ShadowInfo* info = new ShadowInfo();
	if (dirs.size() <= 0) {		
		return 0;
	}
	depthFBO->Bind();
	glClear(GL_DEPTH_BUFFER_BIT);

	//lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_plane, far_plane);
	//lightView = glm::lookAt(lightPos, glm::vec3(0.0f), glm::vec3(0.0, 1.0, 0.0));
	//Matrix4 lightSpaceMatrix = lightProjection * lightView; 
	Matrix4 lightProjection;
	//lightProjection = Matrix4::Orthographic(-20.0, 20.0f, -20.0f, 20.0f, 1.0f, 7.5f);
	//lightProjection = cams[0]->GetOrthographic();
	Vector3 lightPos = dirs[0]->GetGameObject()->GetPosition();
	Matrix4 lightView = Matrix4::LookAt(lightPos, Vector3(), Vector3(0.0, 1.0, 0.0));
	Matrix4 lightSpaceMatrix; 

	for (Camera* cam : cams) {

		glViewport(0, 0, 1024, 1024);
		depthShader->Use();
		lightProjection = cam->GetOrthographic();
		for (MeshRender* mr : mrs) { 			
			lightSpaceMatrix = lightProjection * lightView;

			depthShader->BindMatrix4(lightSpaceMatrixID->id, lightSpaceMatrix);
			for (Mesh* mesh : mr->GetModel()->meshList) {
				depthShader->BindMatrix4(modelMatrixID->id, mr->GetGameObject()->GetTransform()->GetTransformation());
				mesh->Render();
			}
		}
		for (AnimMeshRender* ar : amr) {
			lightSpaceMatrix = lightProjection * lightView;

			depthShader->BindMatrix4(lightSpaceMatrixID->id, lightSpaceMatrix);
			for (AnimMesh* mesh : ar->GetAnimModel()->meshList) {
				depthShader->BindMatrix4(modelMatrixID->id, ar->GetGameObject()->GetTransform()->GetTransformation());
				mesh->Render();
			}
		}



	} 
	depthFBO->Unbind(); 
	info->depthMap = depthFBO->GetDepthMap();
	info->lightSpaceMatrix = lightSpaceMatrix;
	return info;
}