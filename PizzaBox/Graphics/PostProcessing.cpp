#include "PostProcessing.h"
#include <glew.h>
#include "../Resource/ResourceManager.h"


using namespace PizzaBox;

unsigned int PostProcessing::quadVAO = 0;
unsigned int PostProcessing::quadVBO = 0;
Shader* PostProcessing::screenShader = nullptr;
HorizontalBlur*	PostProcessing::hor = nullptr;
VerticalBlur*	PostProcessing::ver = nullptr;
std::string PostProcessing::shadName = "";

bool PostProcessing::Initialize(std::string shaderName) {
	CreateQuad();

	hor = new HorizontalBlur();
	hor->Initialize();
	ver = new VerticalBlur();
	ver->Initialize();

	shadName = shaderName;
	screenShader = ResourceManager::LoadResource<Shader>(shadName);
	if (screenShader == nullptr) {
		Debug::LogError("Screen Shader did not load");
		return false;
	}
	screenShader->Use();
	screenShader->BindInt("screenTexture", 0);


	return true;
}

void PostProcessing::Destroy() {
	glDeleteVertexArrays(1, &quadVAO);
	glDeleteBuffers(1, &quadVBO);
} 

void PostProcessing::DoPostProcessing(unsigned int texture) {
	screenShader->Use(); 
	Start();

	//hor->Update(texture);

	ver->Update(texture);


	screenShader->BindTexture(GL_TEXTURE0, texture);
	glDrawArrays(GL_TRIANGLES, 0, 6);				//glDrawArrays(mode, first, vertex count);

	End();
} 

void PostProcessing::Start() {
	glBindVertexArray(quadVAO);
	glEnableVertexAttribArray(0);
	glDisable(GL_DEPTH_TEST);
}

void PostProcessing::End() {
	glEnable(GL_DEPTH_TEST);
	glDisableVertexAttribArray(0);
	glBindVertexArray(0);
}

void PostProcessing::CreateQuad() {
	// vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
	float quadVertices[] = {
		// positions      // texCoords
		-1.0f,  1.0f,	  0.0f, 1.0f,
		-1.0f, -1.0f,	  0.0f, 0.0f,
		1.0f, -1.0f,	  1.0f, 0.0f,
		-1.0f,  1.0f,     0.0f, 1.0f,
		1.0f, -1.0f,     1.0f, 0.0f,
		1.0f,  1.0f,     1.0f, 1.0f };

	glGenVertexArrays(1, &quadVAO);
	glGenBuffers(1, &quadVBO);
	glBindVertexArray(quadVAO);
	glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
}
