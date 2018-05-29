#include "PostProcessing.h"
#include <glew.h>
#include "../Resource/ResourceManager.h"


using namespace PizzaBox;

unsigned int PostProcessing::quadVAO = 0;
unsigned int PostProcessing::quadVBO = 0;
Shader* PostProcessing::screenShader = nullptr;
HorizontalBlur*	PostProcessing::hor = nullptr;
VerticalBlur*	PostProcessing::ver = nullptr; 
HorizontalBlur*	PostProcessing::hor2 = nullptr;
VerticalBlur*	PostProcessing::ver2 = nullptr;
std::string PostProcessing::shadName = "";

bool PostProcessing::Initialize(std::string shaderName) {
	CreateQuad();

	ResourceManager::AddResource("VerticalShader", new Shader("Resources/Shaders/VerticalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position"));
	ResourceManager::AddResource("HorizontalShader", new Shader("Resources/Shaders/horizontalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position"));
	 
	shadName = shaderName;
	screenShader = ResourceManager::LoadResource<Shader>(shadName);
	if (screenShader == nullptr) {
		Debug::LogError("Screen Shader did not load");
		return false;
	}
	screenShader->Use();
	screenShader->BindInt("screenTexture", 0);

	hor = new HorizontalBlur("HorizontalShader");
	hor->Initialize();
	ver = new VerticalBlur("VerticalShader");
	ver->Initialize();

	hor2 = new HorizontalBlur("HorizontalShader");
	hor2->Initialize();
	ver2 = new VerticalBlur("VerticalShader");
	ver2->Initialize();

	return true;
}

void PostProcessing::Destroy() {
	if (hor != nullptr) {
		hor->Destroy();
		delete hor;
		hor = nullptr;
	}
	if (ver != nullptr) {
		ver->Destroy();
		delete ver;
		ver = nullptr;
	}
	if (hor2 != nullptr) {
		hor2->Destroy();
		delete hor2;
		hor2 = nullptr;
	}
	if (ver2 != nullptr) {
		ver2->Destroy();
		delete ver2;
		ver2 = nullptr;
	} 
	glDeleteVertexArrays(1, &quadVAO);
	glDeleteBuffers(1, &quadVBO);
} 

void PostProcessing::configResize() {  
	hor->ScreenSizeUpdate();
	ver->ScreenSizeUpdate();

	hor2->ScreenSizeUpdate();
	ver2->ScreenSizeUpdate();
}

void PostProcessing::DoPostProcessing(unsigned int texture) { 
	Start();
	
	//post processing effect
	hor->Update(texture, 2); 
	ver->Update(hor->GetTexture(), 2);

	hor2->Update(ver->GetTexture(), 8);
	ver2->Update(hor2->GetTexture(), 8);

	screenShader->BindTexture(GL_TEXTURE0, ver2->GetTexture());

	//Regular screen
	//screenShader->BindTexture(GL_TEXTURE0, texture);
	 
	End();
} 

void PostProcessing::Start() {
	glBindVertexArray(quadVAO);
	glEnableVertexAttribArray(0);
	glDisable(GL_DEPTH_TEST);
	screenShader->Use();
}

void PostProcessing::End() {
	glDrawArrays(GL_TRIANGLES, 0, 6); 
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
