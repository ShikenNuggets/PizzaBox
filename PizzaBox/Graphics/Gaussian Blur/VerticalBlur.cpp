#include "VerticalBlur.h"
#include "../../Tools/Debug.h"
#include <glew.h>

using namespace PizzaBox;

VerticalBlur::VerticalBlur(ScreenCoordinate& sc) {
	verticalShader = new Shader("Resources/Shaders/VerticalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position");
	verticalfbo = new FBO();
	verticalfbo->Initialize(sc);

	verticalShader->BindFloat("targetHeight", verticalfbo->screenSize.y);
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
int VerticalBlur::GetTexture() {
	return verticalfbo->GetColorTexture();
}

void VerticalBlur::Update(int texture) {
	glBindTexture(GL_TEXTURE_2D, texture);

	verticalfbo->SetTexture(texture);

	verticalShader->Use();

	//verticalShader->BindFloat("targetHeight", verticalfbo->screenSize.y);
	verticalShader->BindTexture(GL_TEXTURE0, texture);

	verticalfbo->Render();

}