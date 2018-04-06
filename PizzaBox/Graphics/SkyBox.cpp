#include "SkyBox.h"
#include <SDL_image.h>
#include "../Resource/ResourceManager.h"

using namespace PizzaBox;

SkyBox::SkyBox() {
	
}

SkyBox::~SkyBox() {

}


bool SkyBox::Initialize() {
	skyboxShader = ResourceManager::LoadResource<Shader>("[shader name]");
	
	faces = {
		"",	// right face
		"",	// left face
		"",	// up face
		"",	// down face
		"",	// front face
		""	// back face
	};
	
	SetUpCubeMap(cubemapTexture, faces);

	return true;
}

void SkyBox::Destroy() {

}


void SkyBox::Render(Camera* camera) {

}

void SkyBox::SetUpCubeMap(unsigned int texture, vector<string> faces_) {

}
