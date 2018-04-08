#include "SkyBox.h"
#include <SDL_image.h>
#include "../Resource/ResourceManager.h"

using namespace PizzaBox;

SkyBox::SkyBox() {
	
}

SkyBox::~SkyBox() {

}


bool SkyBox::Initialize(float size) {
	skyboxShader = ResourceManager::LoadResource<Shader>("SkyBoxShader");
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

	//path to textures												Order Need inorder to look ok
	faces = {
		"Resources/SkyboxTextures/mp_cupertin/cupertin-lake_rt.tga",	// right face
		"Resources/SkyboxTextures/mp_cupertin/cupertin-lake_lf.tga",	// left face
		"Resources/SkyboxTextures/mp_cupertin/cupertin-lake_up.tga",	// up face
		"Resources/SkyboxTextures/mp_cupertin/cupertin-lake_dn.tga",	// down face
		"Resources/SkyboxTextures/mp_cupertin/cupertin-lake_bk.tga",	// back face
		"Resources/SkyboxTextures/mp_cupertin/cupertin-lake_ft.tga"		// front face
	};
	cubemapTexture = SetUpCubeMap(faces);
	return true;
}

void SkyBox::Destroy() {
	glDeleteVertexArrays(1, &skyboxVAO);
	glDeleteBuffers(1, &skyboxVAO);
}


void SkyBox::Render(Camera* camera) {
	glDepthFunc(GL_LEQUAL);
	skyboxShader->Use();
	
	GLuint projectionMatrixID = glGetUniformLocation(skyboxShader->Program(), "projectionMatrix");
	GLuint viewMatrixID = glGetUniformLocation(skyboxShader->Program(), "viewMatrix");
	glUniformMatrix4fv(projectionMatrixID, 1, GL_FALSE, camera->GetProjectionMatrix());

	Matrix3 Clean = Matrix3(camera->GetViewMatrix());
	Matrix4 vemMatrix = Matrix4(
		Clean[0], Clean[1], Clean[2], 0.0f,
		Clean[3], Clean[4], Clean[5], 0.0f,
		Clean[6], Clean[7], Clean[8], 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);

	glUniformMatrix4fv(viewMatrixID, 1, GL_FALSE, vemMatrix);

	glBindVertexArray(skyboxVAO);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
	glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);

	glDepthFunc(GL_LESS);
}

unsigned int SkyBox::SetUpCubeMap(vector<string> faces_) {
	unsigned int textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

	for (GLuint i = 0; i < faces_.size(); i++) {
		SDL_Surface* image = IMG_Load(faces_[i].c_str());
		glTexImage2D( GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, image->w, image->h, 0, GL_RGB, GL_UNSIGNED_BYTE, image->pixels);
		SDL_FreeSurface(image);
	}

	//Texture filters
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	return textureID;
}
