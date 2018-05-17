#include "PostProcessing.h"
#include <glew.h>
#include "../Resource/ResourceManager.h"


using namespace PizzaBox;

unsigned int PostProcessing::quadVAO = 0;
unsigned int PostProcessing::quadVBO = 0;
Shader* PostProcessing::screenShader = nullptr;
std::string PostProcessing::shadName = "";

void PostProcessing::Initialize(std::string shaderName) {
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
	 
	shadName = shaderName;
	screenShader = ResourceManager::LoadResource<Shader>(shadName);
	if (screenShader == nullptr) {
		Debug::LogError("Screen Shader did not load");
	}
	screenShader->Use();
	screenShader->BindInt("screenTexture", 0);
}

void PostProcessing::Destroy() {
	ResourceManager::UnloadResource(shadName);
	if (screenShader != nullptr) {
		screenShader->Unload();
		delete screenShader;
		screenShader = nullptr;
	}
	glDeleteVertexArrays(1, &quadVAO);
	glDeleteBuffers(1, &quadVBO);
} 

void PostProcessing::DoPostProcessing(unsigned int texture) {
	screenShader->Use(); 
	Start();

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	glDrawArrays(GL_TRIANGLES, 0, 6);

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

