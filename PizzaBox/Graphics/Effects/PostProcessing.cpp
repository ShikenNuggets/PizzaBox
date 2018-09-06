#include "PostProcessing.h"

#include <glew.h>

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"

using namespace PizzaBox;

unsigned int PostProcessing::quadVAO = 0;
unsigned int PostProcessing::quadVBO = 0;
Shader* PostProcessing::screenShader = nullptr;
Blur* PostProcessing::horizontalBlur1 = nullptr;
Blur* PostProcessing::horizontalBlur2 = nullptr;
Blur* PostProcessing::verticalBlur1 = nullptr; 
Blur* PostProcessing::verticalBlur2 = nullptr;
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

	horizontalBlur1 = new Blur("HorizontalShader");
	if(horizontalBlur1->Initialize() == false){
		Debug::LogError("Horizontal Blur effect could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	horizontalBlur2 = new Blur("HorizontalShader");
	if(horizontalBlur2->Initialize() == false){
		Debug::LogError("Horizontal Blur effect could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	verticalBlur1 = new Blur("VerticalShader");
	if(verticalBlur1->Initialize() == false){
		Debug::LogError("Vertical Blur effect could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	verticalBlur2 = new Blur("VerticalShader");
	if(verticalBlur2->Initialize() == false){
		Debug::LogError("Vertical Blur effect could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void PostProcessing::Destroy(){
	if(horizontalBlur1 != nullptr){
		horizontalBlur1->Destroy();
		delete horizontalBlur1;
		horizontalBlur1 = nullptr;
	}

	if(horizontalBlur2 != nullptr){
		horizontalBlur2->Destroy();
		delete horizontalBlur2;
		horizontalBlur2 = nullptr;
	}

	if(verticalBlur1 != nullptr){
		verticalBlur1->Destroy();
		delete verticalBlur1;
		verticalBlur1 = nullptr;
	}
	
	if(verticalBlur2 != nullptr){
		verticalBlur2->Destroy();
		delete verticalBlur2;
		verticalBlur2 = nullptr;
	} 

	if(screenShader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		screenShader = nullptr;
	}

	glDeleteVertexArrays(1, &quadVAO);
	glDeleteBuffers(1, &quadVBO);
} 

void PostProcessing::OnResize(){
	horizontalBlur1->OnResize();
	horizontalBlur2->OnResize();

	verticalBlur1->OnResize();
	verticalBlur2->OnResize();
}

void PostProcessing::DoPostProcessing(GLuint texture_){ 
	Start();
	
	//post processing effect
	//horizontalBlur1->Update(Blur::Mode::horizontal, texture_, 2); 
	//verticalBlur1->Update(Blur::Mode::vertical, horizontalBlur1->GetTexture(), 2);

	//horizontalBlur2->Update(Blur::Mode::horizontal, verticalBlur1->GetTexture(), 8);
	//verticalBlur2->Update(Blur::Mode::vertical, horizontalBlur2->GetTexture(), 8);

	//screenShader->BindTexture(GL_TEXTURE0, verticalBlur2->GetTexture());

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
