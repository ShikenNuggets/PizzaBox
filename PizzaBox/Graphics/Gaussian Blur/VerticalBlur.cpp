#include "VerticalBlur.h"
#include "../../Tools/Debug.h"
#include <glew.h>

using namespace PizzaBox;

VerticalBlur::VerticalBlur(ScreenCoordinate& sc) {
	verticalShader = new Shader("Resources/Shaders/VerticalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position");
	verticalfbo = new FBO();
	verticalfbo->Initialize(sc);

	verticalShader->BindFloat("targetHeight", verticalfbo->screenSize.y);

	glActiveTexture(GL_TEXTURE1);
}


VerticalBlur::~VerticalBlur() {
	if (verticalShader != nullptr) {
		delete verticalShader;
		verticalShader = nullptr;
	}
	if (verticalfbo != nullptr) {
		verticalfbo->Destroy();
		delete verticalfbo;
		verticalfbo = nullptr;
	}
}

void VerticalBlur::Update(int texture) {
	glBindTexture(GL_TEXTURE_2D, texture);

	verticalShader->Use();

	verticalShader->BindTexture(GL_TEXTURE1, texture);

	verticalfbo->Render(); 
}