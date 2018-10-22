#include "SkyBoxResource.h"

#include <vector>

#include <SDL_image.h>

#include "../../Tools/Debug.h"

using namespace PizzaBox;

SkyBoxResource::SkyBoxResource(const std::string fileName_) : Resource(fileName_){
}

SkyBoxResource::~SkyBoxResource(){
} 

bool SkyBoxResource::Load(){
	std::vector<std::string> faces = {
		fileName + "/right.png",
		fileName + "/left.png",
		fileName + "/up.png",
		fileName + "/down.png",
		fileName + "/back.png",
		fileName + "/front.png"
	};

	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

	for (GLuint i = 0; i < faces.size(); i++) {
		SDL_Surface* image = IMG_Load(faces[i].c_str());
		if(image == nullptr){
			Debug::LogError("Could not load image " + faces[i] + "!");
			return false;
		}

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

void SkyBoxResource::Unload(){
	glDeleteTextures(1, &textureID);
}