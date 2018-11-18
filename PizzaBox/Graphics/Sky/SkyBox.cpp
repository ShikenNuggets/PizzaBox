#include "SkyBox.h"

#include "../../Resource/ResourceManager.h"
#include "../../Core/Time.h"
#include "../../Math/Matrix.h"

using namespace PizzaBox;

SkyBox::SkyBox(std::string skyboxFile_, std::string shaderName_, float size_, float rotateSpeed_) : Sky(shaderName_, size_, rotateSpeed_), vao(), vbo(GL_ARRAY_BUFFER), fileName(skyboxFile_), file(nullptr){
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

	//glBindVertexArray(vao);
	//glBindBuffer(GL_ARRAY_BUFFER, vbo);
	//glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
	//glEnableVertexAttribArray(0);
	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	vao.Bind();
	vbo.Bind();
	vbo.SetBufferData(sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
	vao.SetupVertexAttribute(0, 3, 3 * sizeof(float), (GLvoid*)(0));

	vbo.Unbind();
	vao.Unbind();

	return true;
}

void SkyBox::Destroy(){
	//glDeleteVertexArrays(1, &vao);
	//glDeleteBuffers(1, &vao);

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
	//handles rotation
	rotation += rotateSpeed * Time::DeltaTime();
	viewMatrix *= Matrix4::Rotate(rotation, Vector3(0.0f, 1.0f, 0.0f));
	//end of rotation

	shader->BindMatrix4(projectionMatrixID->id, camera->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, viewMatrix);
	
	shader->BindCubeMap(GL_TEXTURE0, file->TextureID());

	//glBindVertexArray(vao);
	vao.Bind();
	glDrawArrays(GL_TRIANGLES, 0, 36);
	//glBindVertexArray(0);
	vao.Unbind();
	shader->UnbindCubeMap(GL_TEXTURE0);

	glDepthFunc(GL_LESS);
}