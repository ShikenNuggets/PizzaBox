#include "SkyFile.h"
#include <SDL_image.h>
#include <glew.h>

using namespace PizzaBox;


SkyFile::SkyFile(const std::string fileName_) : Resource(fileName_) {

}

SkyFile::~SkyFile() {

} 

bool SkyFile::Load() {

	std::vector<std::string> faces = {
		"Resources/SkyboxTextures/" + fileName + "/" + fileName + "_rt.tga",	// right face
		"Resources/SkyboxTextures/" + fileName + "/" + fileName + "_lf.tga",	// left face
		"Resources/SkyboxTextures/" + fileName + "/" + fileName + "_up.tga",	// up face
		"Resources/SkyboxTextures/" + fileName + "/" + fileName + "_dn.tga",	// down face
		"Resources/SkyboxTextures/" + fileName + "/" + fileName + "_bk.tga",	// back face
		"Resources/SkyboxTextures/" + fileName + "/" + fileName + "_ft.tga"		// front face
	};

	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

	for (GLuint i = 0; i < faces.size(); i++) {
		SDL_Surface* image = IMG_Load(faces[i].c_str());
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, image->w, image->h, 0, GL_RGB, GL_UNSIGNED_BYTE, image->pixels);
		SDL_FreeSurface(image);
	}

	//Texture filters
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	return true;
}

void SkyFile::Unload() {

}
