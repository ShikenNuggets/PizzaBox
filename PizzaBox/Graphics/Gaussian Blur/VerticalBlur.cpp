#include "VerticalBlur.h"
#include "../../Tools/Debug.h"
#include <glew.h>
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"

using namespace PizzaBox;

VerticalBlur::VerticalBlur(std::string shaderName) { 
	verticalShader = ResourceManager::LoadResource<Shader>(shaderName);
}
 
VerticalBlur::~VerticalBlur() {  
}

bool VerticalBlur::Initialize() {  
	if (verticalShader == nullptr) {
		Debug::LogError("vertical Shader did not load");
		return false;
	}
	fbo = new FBO(RenderEngine::ScreenSize());
	fbo->frameBuffer = fbo->CreateFrameBuffer();
	fbo->ColorTexture = fbo->CreateColorTextureAttachment();
	fbo->DepthBuffer = fbo->CreateDepthBufferAttachment();
	if (fbo->CheckFBOStatus() == false) {
		Debug::LogError("FBO could not be initialized!", __FILE__, __LINE__);
		return false;
	}
	fbo->UnBindFrameBuffer(); 
	return true;
}

void VerticalBlur::Update(unsigned int texture, int blurStrength) { 
	verticalShader->Use(); 
	verticalShader->BindFloat("targetHeight", RenderEngine::ScreenSize().y / blurStrength);
	verticalShader->BindTexture(GL_TEXTURE0, texture);

	fbo->BindFrameBuffer();
	glClear(GL_COLOR_BUFFER_BIT); 
	glDrawArrays(GL_TRIANGLES, 0, 6);
	fbo->UnBindFrameBuffer();
} 
unsigned int VerticalBlur::GetTexture() {
	return fbo->GetColorTexture();
}
 