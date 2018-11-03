#include "SkyBox.h"

#include "../../Resource/ResourceManager.h"
#include "../../Core/Time.h"
#include "../../Math/Matrix.h"

using namespace PizzaBox;

SkyBox::SkyBox(std::string skyboxFile_, std::string shaderName_, float size_, float rotateSpeed_) : Sky(shaderName_, size_, rotateSpeed_), fileName(skyboxFile_){
}

SkyBox::~SkyBox(){
}

bool SkyBox::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError("Could not load shader " + shaderName + "!", __FILE__, __LINE__);
		return false;
	}

	file = ResourceManager::LoadResource<SkyBoxResource>(fileName);
	if(file == nullptr){
		Debug::LogError("Could not load SkyboxResource " + fileName + "!", __FILE__, __LINE__);
		return false;
	}

	float skyboxVertices[] = {
		// positions          
		-size,  size, -size,
		-size, -size, -size,
		size, -size, -size,
		size, -size, -size,
		size,  size, -size,
		-size,  size, -size,

		-size, -size,  size,
		-size, -size, -size,
		-size,  size, -size,
		-size,  size, -size,
		-size,  size,  size,
		-size, -size,  size,

		size, -size, -size,
		size, -size,  size,
		size,  size,  size,
		size,  size,  size,
		size,  size, -size,
		size, -size, -size,

		-size, -size,  size,
		-size,  size,  size,
		size,  size,  size,
		size,  size,  size,
		size, -size,  size,
		-size, -size,  size,

		-size,  size, -size,
		size,  size, -size,
		size,  size,  size,
		size,  size,  size,
		-size,  size,  size,
		-size,  size, -size,

		-size, -size, -size,
		-size, -size,  size,
		size, -size, -size,
		size, -size, -size,
		-size, -size,  size,
		size, -size,  size
	};

	glGenVertexArrays(1, &skyboxVAO);
	glGenBuffers(1, &skyboxVBO);
	glBindVertexArray(skyboxVAO);
	glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

	return true;
}

void SkyBox::Destroy(){
	glDeleteVertexArrays(1, &skyboxVAO);
	glDeleteBuffers(1, &skyboxVAO);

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
	//handles rotation
	rotation += rotateSpeed * Time::DeltaTime();
	viewMatrix *= Matrix4::Rotate(rotation, Vector3(0.0f, 1.0f, 0.0f));
	//end of rotation

	shader->BindMatrix4("projectionMatrix", camera->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", viewMatrix);
	
	shader->BindCubeMap(GL_TEXTURE0, file->TextureID());

	glBindVertexArray(skyboxVAO);
	glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);
	shader->UnbindCubeMap(GL_TEXTURE0);

	glDepthFunc(GL_LESS);
}