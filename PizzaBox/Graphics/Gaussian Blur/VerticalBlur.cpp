#include "VerticalBlur.h"
#include "../../Tools/Debug.h"
#include <glew.h>
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"

using namespace PizzaBox;

VerticalBlur::VerticalBlur() {
	ResourceManager::AddResource("VerticalShader", new Shader("Resources/Shaders/VerticalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position"));
	verticalShader = ResourceManager::LoadResource<Shader>("VerticalShader"); 
}
 
VerticalBlur::~VerticalBlur() {  
}

bool VerticalBlur::Initialize() {  
	if (verticalShader == nullptr) {
		Debug::LogError("vertical Shader did not load");
		return false;
	}

	//bind basic attrbuite to shader
	verticalShader->Use();
	verticalShader->BindFloat("targetHeight", RenderEngine::ScreenSize().y / 8);

	return true;
}

void VerticalBlur::Update(unsigned int texture) { 
	verticalShader->Use(); 
	verticalShader->BindTexture(GL_TEXTURE0, texture); 
} 