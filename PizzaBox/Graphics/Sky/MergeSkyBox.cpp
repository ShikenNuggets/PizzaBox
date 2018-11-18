#include "MergeSkyBox.h"

#include "../../Core/Time.h"
#include "../../Resource/ResourceManager.h"

using namespace PizzaBox;

MergeSkyBox::MergeSkyBox(std::string skyboxFile_, std::string skyboxFile2, std::string shaderName_, float size_, float rotateSpeed_) : Sky(shaderName_, size_, rotateSpeed_), vao(), vbo(GL_ARRAY_BUFFER), fileName(skyboxFile_), fileName2(skyboxFile2), file(nullptr), file2(nullptr), time(0.0f), blendFactorID(nullptr), skybox1ID(false), skybox2ID(false){
}
 
MergeSkyBox::~MergeSkyBox(){
}
 
bool MergeSkyBox::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError("Could not load shader " + shaderName + "!", __FILE__, __LINE__);
		return false;
	}

	projectionMatrixID = new Uniform(shader, "projectionMatrix");
	viewMatrixID = new Uniform(shader, "viewMatrix");
	blendFactorID = new Uniform(shader, "blendFactor");
	skybox1ID = new Uniform(shader, "skybox1");
	skybox2ID = new Uniform(shader, "skybox2");

	file = ResourceManager::LoadResource<SkyBoxResource>(fileName);
	if(file == nullptr){
		Debug::LogError("Could not load SkyboxResource " + fileName + "!", __FILE__, __LINE__);
		return false;
	}

	file2 = ResourceManager::LoadResource<SkyBoxResource>(fileName2);
	if(file2 == nullptr){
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

	//glGenVertexArrays(1, &vao);
	//glGenBuffers(1, &vbo);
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

void MergeSkyBox::Destroy(){
	//glDeleteVertexArrays(1, &vao);
	//glDeleteBuffers(1, &vao);

	if(file != nullptr){
		ResourceManager::UnloadResource(fileName);
		file = nullptr;
	}

	if(file2 != nullptr){
		ResourceManager::UnloadResource(fileName2);
		file2 = nullptr;
	}

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

void MergeSkyBox::Render(Camera* camera){
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_BLEND);
	shader->Use(); 

	Matrix4 viewMatrix = Matrix4(Matrix3(camera->GetViewMatrix())); 
	//handles rotation
	rotation += rotateSpeed * Time::DeltaTime();
	viewMatrix *= Matrix4::Rotate(rotation, Vector3(0.0f, 1.0f, 0.0f));
	//end of rotation

	shader->BindMatrix4(projectionMatrixID->id, camera->GetProjectionMatrix());
	shader->BindMatrix4(viewMatrixID->id, viewMatrix);
	 
	//glBindVertexArray(vao);
	vao.Bind();

	BindTexture();

	glDrawArrays(GL_TRIANGLES, 0, 36);
	//glBindVertexArray(0);
	vao.Unbind();

	shader->UnbindCubeMap(GL_TEXTURE0);
	shader->UnbindCubeMap(GL_TEXTURE1);

	glDisable(GL_BLEND);
	glDepthFunc(GL_LESS);
}

void MergeSkyBox::BindTexture(){
	time += Time::DeltaTime(); 
	if(time > 40){
		time = 0.0f;
	}
	int texture1, texture2;
	float blendFactor;
	if(time >= 0 && time < 10){
		texture1 = file2->TextureID();
		texture2 = file2->TextureID();
		blendFactor = (time - 0) / (10 - 0);
	}else if (time >= 10 && time < 20){
		texture1 = file2->TextureID();
		texture2 = file->TextureID();
		blendFactor = (time - 10)/(20 - 10);
	}else if (time >= 20 && time < 30){
		texture1 = file->TextureID();
		texture2 = file->TextureID();
		blendFactor = (time - 20) / (30 - 20);
	}else{
		texture1 = file->TextureID();
		texture2 = file2->TextureID();
		blendFactor = (time - 30) / (40 - 30);
	} 
	shader->BindFloat(blendFactorID->id, blendFactor);
	shader->BindCubeMap(GL_TEXTURE0, texture1);
	shader->BindInt(skybox1ID->id, 0);
	shader->BindCubeMap(GL_TEXTURE1, texture2);
	shader->BindInt(skybox2ID->id, 1);
}

GLuint MergeSkyBox::GetSkyboxTexture(){
	return file->TextureID();
}