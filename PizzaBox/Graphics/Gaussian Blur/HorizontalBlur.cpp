#include "HorizontalBlur.h"
#include "../../Tools/Debug.h"
#include <glew.h>

using namespace PizzaBox;

HorizontalBlur::HorizontalBlur(ScreenCoordinate& sc) {
	horizontalShader = new Shader("Resources/Shaders/horizontalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position");

	horizontalfbo = new FBO(sc);
	horizontalfbo->frameBuffer		= horizontalfbo->CreateFrameBuffer();
	horizontalfbo->ColorTexture		= horizontalfbo->CreateColorTextureAttachment();
	horizontalfbo->DepthBuffer		= horizontalfbo->CreateDepthBufferAttachment();
	if (horizontalfbo->CheckFBOStatus() == false) {
		Debug::LogError("FBO could not be initialized!", __FILE__, __LINE__);
	}

	horizontalShader->BindFloat("targetWidth", horizontalfbo->screenSize.x); 
}


HorizontalBlur::~HorizontalBlur() {
	if (horizontalShader != nullptr) {
		delete horizontalShader;
		horizontalShader = nullptr;
	}
	if (horizontalfbo != nullptr) {
		horizontalfbo->Destroy();
		delete horizontalfbo;
		horizontalfbo = nullptr;
	}
}

void HorizontalBlur::Update(int texture) {
	horizontalfbo->Render();

	

	horizontalShader->Use();
	glBindTexture(GL_TEXTURE_2D, texture);
	horizontalShader->BindTexture(GL_TEXTURE0, texture);

	
}