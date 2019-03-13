#include "SkyBox.h"

#include "Core/Time.h"
#include "Graphics/RenderEngine.h"
#include "Math/Matrix.h"
#include "Resource/ResourceManager.h"

using namespace PizzaBox;

SkyBox::SkyBox(std::string skyboxFile_, std::string shaderName_, float size_, float rotateSpeed_) : Sky(shaderName_, size_, rotateSpeed_), vao(), vbo(GL_ARRAY_BUFFER), fileName(skyboxFile_), file(nullptr){
	fogColorID = nullptr;
}

SkyBox::~SkyBox(){
}

bool SkyBox::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError("Could not load shader " + shaderName + "!", __FILE__, __LINE__);
		return false;
	}

	projectionMatrixID = new Uniform(shader, "projectionMatrix");
	viewMatrixID = new Uniform(shader, "viewMatrix");

	file = ResourceManager::LoadResource<SkyBoxResource>(fileName);
	if(file == nullptr){
		Debug::LogError("Could not load SkyboxResource " + fileName + "!", __FILE__, __LINE__);
		return false;
	}  

	for(float& vert : skyboxVertices){
		vert *= size;
	}

	vao.Bind();
	vbo.Bind();

	vbo.SetBufferData(sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
	vao.SetupVertexAttribute(0, 3, 3 * sizeof(float), (GLvoid*)(0));

	vbo.Unbind();
	vao.Unbind();

	fogColorID = new Uniform(shader, "fogColor");

	return true;
}

void SkyBox::Destroy(){ 
	if(fogColorID != nullptr){
		delete fogColorID;
		fogColorID = nullptr;
	}

	if(projectionMatrixID != nullptr){
		delete projectionMatrixID;
		projectionMatrixID = nullptr;
	}

	if(viewMatrixID != nullptr){
		delete viewMatrixID;
		viewMatrixID = nullptr;
	}

	if(file != nullptr){
		ResourceManager::UnloadResource(fileName);
		file = nullptr;
	}

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

GLuint SkyBox::GetSkyboxTexture(){
	return file->TextureID();
}

void SkyBox::Render(Camera* camera){ 
	glDepthFunc(GL_LEQUAL);
	shader->Use();
	   
	Matrix4 viewMatrix = Matrix4(Matrix3(camera->GetViewMatrix()));
	//Handles rotation
	rotation += rotateSpeed * Time::DeltaTime();
	viewMatrix *= Matrix4::Rotate(rotation, Vector3(0.0f, 1.0f, 0.0f));

	//Handles Scale 
	if(camera->GetRenderMode() == Camera::RenderMode::Orthographic && size > 20.0f){
		SetSize(20.0f);
	}else if(camera->GetRenderMode() == Camera::RenderMode::Perspective && size < 1000.0f){
		SetSize(1000.0f);
	}
	//viewMatrix *= Matrix4::Scale(Vector3(size, size, size));

	shader->BindMatrix4(projectionMatrixID->id, camera->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, viewMatrix);
	
	shader->BindCubeMap(GL_TEXTURE0, file->TextureID());
	shader->BindColor(fogColorID->id, RenderEngine::GetFogColor());

	vao.Bind();
	glDrawArrays(GL_TRIANGLES, 0, 36); 
	vao.Unbind();
	shader->UnbindCubeMap(GL_TEXTURE0);

	glDepthFunc(GL_LESS);
}