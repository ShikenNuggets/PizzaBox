#include "HorizontalBlur.h"
#include "../../Tools/Debug.h"
#include <glew.h>
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"

using namespace PizzaBox;

HorizontalBlur::HorizontalBlur(std::string shaderName) { 
	horizontalShader = ResourceManager::LoadResource<Shader>(shaderName);
}
 
HorizontalBlur::~HorizontalBlur() {  
}

bool HorizontalBlur::Initialize() { 
	if (horizontalShader == nullptr) {
		Debug::LogError("Horizontal Shader did not load");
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

void HorizontalBlur::Update(unsigned int texture, int blurStrength) { 
	horizontalShader->Use(); 
	horizontalShader->BindFloat("targetWidth", RenderEngine::ScreenSize().x / blurStrength);
	horizontalShader->BindTexture(GL_TEXTURE0, texture);
	  
	fbo->BindFrameBuffer();
	glClear(GL_COLOR_BUFFER_BIT);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	fbo->UnBindFrameBuffer(); 
}
unsigned int HorizontalBlur::GetTexture() {
	return fbo->GetColorTexture();
} 