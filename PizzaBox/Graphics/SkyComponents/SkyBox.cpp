#include "SkyBox.h"
#include <SDL_image.h>
#include "../../Resource/ResourceManager.h"
#include "SkyFile.h"
#include "../../Core/Time.h"
#include "../../Math/MatrixMath.h"

using namespace PizzaBox;

SkyBox::SkyBox(string skyboxFile) : Sky() {
	cubemapTexture = ResourceManager::LoadResource<SkyFile>(skyboxFile)->textureID;
}

SkyBox::~SkyBox() {

}


bool SkyBox::Initialize(float size, string shaderName) {
	skyShader = ResourceManager::LoadResource<Shader>(shaderName);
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

void SkyBox::Destroy() {
	glDeleteVertexArrays(1, &skyboxVAO);
	glDeleteBuffers(1, &skyboxVAO);
}


void SkyBox::Render(Camera* camera) {
	glDepthFunc(GL_LEQUAL);
	skyShader->Use();
	
	skyShader->BindMatrix4("projectionMatrix", camera->GetProjectionMatrix());
	 
	Matrix3 Clean = Matrix3(camera->GetViewMatrix());
	Matrix4 viewMatrix = Matrix4(
		Clean[0], Clean[1], Clean[2], 0.0f,
		Clean[3], Clean[4], Clean[5], 0.0f,
		Clean[6], Clean[7], Clean[8], 0.0f,
		0.0f,		  0.0f,		0.0f, 1.0f);

	//handles rotation
	rotate += rotateSpeed * Time::DeltaTime();
	viewMatrix *= MatrixMath::Rotate(rotate, Vector3(0.0f, 1.0f, 0.0f));
	//end of rotation

	skyShader->BindMatrix4("viewMatrix", viewMatrix);
	

	glBindVertexArray(skyboxVAO);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
	glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);

	glDepthFunc(GL_LESS);
}


