#include "PostProcessing.h"

#include <glew.h>

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"

using namespace PizzaBox;

unsigned int PostProcessing::quadVAO = 0;
unsigned int PostProcessing::quadVBO = 0;
Shader* PostProcessing::screenShader = nullptr; 
std::string PostProcessing::shaderName = "";

bool PostProcessing::Initialize(std::string shaderName_){
	CreateQuad();

	ResourceManager::AddResource("VerticalShader", new Shader("Resources/Shaders/VerticalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position"));
	ResourceManager::AddResource("HorizontalShader", new Shader("Resources/Shaders/horizontalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position"));
	 
	shaderName = shaderName_;
	screenShader = ResourceManager::LoadResource<Shader>(shaderName);
	if(screenShader == nullptr){
		Debug::LogError("Screen shader could not be loaded!", __FILE__, __LINE__);
		return false;
	}
	screenShader->Use();
	screenShader->BindInt("screenTexture", 0);

	return true;
}

void PostProcessing::Destroy(){
	if(screenShader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		screenShader = nullptr;
	}

	glDeleteVertexArrays(1, &quadVAO);
	glDeleteBuffers(1, &quadVBO);
} 

void PostProcessing::OnResize(){
}

void PostProcessing::DoPostProcessing(GLuint texture_){ 
	Start();

	//Regular screen
	screenShader->BindTexture(GL_TEXTURE0, texture_);
	 
	End();
} 

void PostProcessing::Start(){
	//Fixes the view port for displaying
	glViewport(static_cast<GLint>(0), static_cast<GLint>(0), static_cast<GLsizei>(RenderEngine::ScreenSize().x), static_cast<GLsizei>(RenderEngine::ScreenSize().y));

	glBindVertexArray(quadVAO);
	glEnableVertexAttribArray(0);
	glDisable(GL_DEPTH_TEST);
	screenShader->Use();
}

void PostProcessing::End(){
	glDrawArrays(GL_TRIANGLES, 0, 6); 
	glEnable(GL_DEPTH_TEST);
	glDisableVertexAttribArray(0);
	glBindVertexArray(0);
}

void PostProcessing::CreateQuad(){
	//vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
	float quadVertices[] = {
		//positions      //texCoords
		-1.0f,  1.0f,	  0.0f, 1.0f,
		-1.0f, -1.0f,	  0.0f, 0.0f,
		1.0f, -1.0f,	  1.0f, 0.0f,
		-1.0f,  1.0f,     0.0f, 1.0f,
		1.0f, -1.0f,     1.0f, 0.0f,
		1.0f,  1.0f,     1.0f, 1.0f
	};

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
