#include "HorizontalBlur.h"
#include "../../Tools/Debug.h"
#include <glew.h>
#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"

using namespace PizzaBox;

HorizontalBlur::HorizontalBlur( ) {  
	ResourceManager::AddResource("HorizontalShader", new Shader("Resources/Shaders/horizontalBlurVert.glsl", "Resources/Shaders/blurFrag.glsl", 1, 0, "position"));
	horizontalShader = ResourceManager::LoadResource<Shader>("HorizontalShader");
}
 
HorizontalBlur::~HorizontalBlur() {  
}

bool HorizontalBlur::Initialize() { 
	if (horizontalShader == nullptr) {
		Debug::LogError("Horizontal Shader did not load");
		return false;
	}
	//bind basic attrbuite to shader
	horizontalShader->Use();
	horizontalShader->BindFloat("targetWidth", RenderEngine::ScreenSize().x / 8);

	return true;
}

void HorizontalBlur::Update(unsigned int texture) {
	horizontalShader->Use(); 
	horizontalShader->BindTexture(GL_TEXTURE0, texture); 
}
 