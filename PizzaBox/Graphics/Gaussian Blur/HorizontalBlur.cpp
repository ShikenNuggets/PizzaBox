#include "HorizontalBlur.h"

#include <glew.h>

using namespace PizzaBox;

HorizontalBlur::HorizontalBlur(ScreenCoordinate& sc) {
	horizontalShader = new Shader("Resources/Shaders/horizontalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position");
	horizontalfbo = new FBO();
	horizontalfbo->Initialize(sc);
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
	glBindTexture(GL_TEXTURE_2D, texture);

	horizontalShader->Use();

	horizontalShader->BindFloat("targetWidth", horizontalfbo->screenSize.x);
	horizontalShader->BindTexture(GL_TEXTURE0, texture);

	horizontalfbo->Render();
}

int HorizontalBlur::GetTexture() {
	return horizontalfbo->GetColorTexture();
}