#include "Shadows.h"

#include "Animation/AnimMeshRender.h"
#include "Graphics/Camera.h"
#include "Graphics/Shader.h"
#include "Graphics/Lighting/DirectionalLight.h"
#include "Graphics/Models/MeshRender.h"
#include "Math/Math.h"
#include "Resource/ResourceManager.h"

using namespace PizzaBox;

Shadows::Shadows(const std::string& depthShaderName_, unsigned int resolution_) : shadowResolution(resolution_), box(nullptr), depthFBO(nullptr), animDepthShader(nullptr), depthShader(nullptr), animDepthShaderName("AnimDepthShader"), depthShaderName(depthShaderName_){
} 

Shadows::~Shadows(){
}

bool Shadows::Initialize(){
	depthFBO = new ShadowFBO(ScreenCoordinate(shadowResolution, shadowResolution));
	if(depthFBO->Initialize() == false){
		Debug::LogError("Shadow Fbo could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	depthShader = ResourceManager::LoadResource<Shader>(depthShaderName);
	if(depthShader == nullptr){
		Debug::LogError("Could not load " + depthShaderName + "!", __FILE__, __LINE__);
		return false;
	}

	animDepthShader = ResourceManager::LoadResource<Shader>(animDepthShaderName);
	if(animDepthShader == nullptr){
		Debug::LogError("Could not load " + animDepthShaderName + "!", __FILE__, __LINE__);
		return false;
	}

	box = new ShadowBox();
	
	return true;
}

void Shadows::Destroy(){
	if(depthShader != nullptr){
		ResourceManager::UnloadResource(depthShaderName);
		depthShader = nullptr;
	}

	if(animDepthShader != nullptr){
		ResourceManager::UnloadResource(animDepthShaderName);
		animDepthShader = nullptr;
	}
}

void Shadows::Render(ShadowInfo& info, const std::vector<Camera*>& cams_, const std::vector<MeshRender*>& mrs_, const std::vector<AnimMeshRender*>& amrs_, const std::vector<DirectionalLight*>& dirs_){
	if(dirs_.size() <= 0){
		return;
	}

	box->UpdateBox(cams_[0]);
	 
	Vector3 lightDir = dirs_[0]->GetGameObject()->GetTransform()->GetForward();
	Matrix4 lightSpaceMatrix = Matrix4();

	//Update projection
	Matrix4 lightProjection = Matrix4::Identity();
	lightProjection[0] = 2.0f / box->GetWidth();
	lightProjection[5] = 2.0f / box->GetHeight();
	lightProjection[10] = -2.0f / box->GetLength();
	lightProjection[15] = 1.0f;

	//Update Light View
	Matrix4 lightView = Matrix4::Identity();
	lightView *= dirs_[0]->GetGameObject()->GlobalRotationQuat().ToMatrix4().Inverse();
	lightView *= Matrix4::Translate(box->GetCenter()).Inverse();

	lightSpaceMatrix = lightProjection * lightView;

	box->SetLightViewMatrix(lightView);

	glEnable(GL_DEPTH_TEST);

	//Cull front faces while doing shadow calculations, prevents Peter Panning
	glCullFace(GL_FRONT);
	//Render Scene for depth map
	depthFBO->Bind();
	glClear(GL_DEPTH_BUFFER_BIT);

	for(Camera* cam : cams_){
		glViewport(0, 0, shadowResolution, shadowResolution);
		depthShader->Use(); 
		for(MeshRender* mr : mrs_){
			depthShader->BindMatrix4("lightSpaceMatrix", lightSpaceMatrix);
			for(Mesh* mesh : mr->GetModel()->meshList){
				depthShader->BindMatrix4("model", mr->GetGameObject()->GetTransform()->GetTransformation());
				mesh->Render();
			}
		}

		animDepthShader->Use();
		for(AnimMeshRender* ar : amrs_){
			animDepthShader->BindMatrix4("lightSpaceMatrix", lightSpaceMatrix);
			ar->BindSkeletonInstance(animDepthShader);

			for(AnimMesh* mesh : ar->GetAnimModel()->meshList){
				animDepthShader->BindMatrix4("model", ar->GetGameObject()->GetTransform()->GetTransformation());
				mesh->Render();
			}
		}
	}

	depthFBO->Unbind(); 

	//Reset culling to cull back faces
	glCullFace(GL_BACK);

	info.depthMap = depthFBO->GetDepthMap();
	info.lightSpaceMatrix = lightSpaceMatrix;
}