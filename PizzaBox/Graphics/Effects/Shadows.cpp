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

	box = new ShadowBox();
	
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

void Shadows::Render(ShadowInfo& info, std::vector<Camera*> cams, std::vector<MeshRender*> mrs, std::vector<class AnimMeshRender*> amr, std::vector<DirectionalLight*> dirs) {
	if (dirs.size() <= 0) {		
		return;
	} 
	box->UpdateBox(cams[0]);
	 
	Vector3 lightDir = dirs[0]->GetGameObject()->GetTransform()->GetForward(); 
	Matrix4 lightSpaceMatrix = Matrix4();
	 
	//-------------------------------------------------------------------------------------
	// Update projection
	Matrix4 lightProjection = Matrix4::Identity();
	lightProjection[0] = 2.0f / box->GetWidth();
	lightProjection[5] = 2.0f / box->GetHeight();
	lightProjection[10] = -2.0f / box->GetLength();
	lightProjection[15] = 1.0f;
	//-------------------------------------------------------------------------------------
	// Update Light View
	Matrix4 lightView = Matrix4::Identity(); 
	Vector3 direction = lightDir.Normalized(); 
	float pitch = Math::Acos(Vector2(direction.x, direction.z).Magnitude());
	lightView *= Matrix4::Rotate(pitch, Vector3(1.0f, 0.0f, 0.0f));
	float yaw = Math::Atan(direction.x / direction.z);
	yaw = direction.z > 0 ? yaw - 180 : yaw;
	lightView *= Matrix4::Rotate(-yaw, Vector3(0.0f, 1.0f, 0.0f));
	lightView *= Matrix4::Translate(-(box->GetCenter()));
	// ------------------------------------------------------------------------------------
	lightSpaceMatrix = lightProjection * lightView; 
	 
	box->SetlightViewMatrix(lightView);

	glEnable(GL_DEPTH_TEST);
	glCullFace(GL_FRONT);
	// Render Scene for depth map
	depthFBO->Bind();
	glClear(GL_DEPTH_BUFFER_BIT);
	  
	for (Camera* cam : cams) { 
		glViewport(0, 0, 1024, 1024);
		depthShader->Use(); 
		for (MeshRender* mr : mrs) { 		 
			depthShader->BindMatrix4(lightSpaceMatrixID->id, lightSpaceMatrix);
			for (Mesh* mesh : mr->GetModel()->meshList) {
				depthShader->BindMatrix4(modelMatrixID->id, mr->GetGameObject()->GetTransform()->GetTransformation());
				mesh->Render();
			}
		}
		/*for (AnimMeshRender* ar : amr) { 
			depthShader->BindMatrix4(lightSpaceMatrixID->id, lightSpaceMatrix);
			for (AnimMesh* mesh : ar->GetAnimModel()->meshList) {
				depthShader->BindMatrix4(modelMatrixID->id, ar->GetGameObject()->GetTransform()->GetTransformation());
				mesh->Render();
			}
		}*/ 
	} 
	depthFBO->Unbind(); 

	glCullFace(GL_BACK);

	Matrix4 offset = Matrix4::Identity();
	offset *= Matrix4::Translate(Vector3(0.5f, 0.5f, 0.5f));
	offset *= Matrix4::Scale(Vector3(0.5f, 0.5f, 0.5f));

	info.depthMap = depthFBO->GetDepthMap();
	info.lightSpaceMatrix = lightSpaceMatrix * offset;

	glBindTexture(GL_TEXTURE_2D, depthFBO->GetDepthMap());
}