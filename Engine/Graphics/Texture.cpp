#include "Texture.h"

#include <SDL_Image.h>
#include <glew.h>

#include "../Tools/Debug.h"

using namespace Vault;

Texture::Texture(std::string filePath) : Resource(){
	fileName = filePath;
}

Texture::~Texture(){}

bool Texture::Load(){
	//get shader for textures
	//shader = new Shader("textureVert.glsl", "textureFrag.glsl", 3, 0, "vVertex", 1, "vNormal", 2, "texCoords");
	glGenTextures(2, textureID);
	glBindTexture(GL_TEXTURE_2D, textureID[0]);
	///Load the image from the hard drive 
	SDL_Surface *textureSurface = IMG_Load(fileName.c_str());
	if (textureSurface == nullptr) {
		Debug::LogWarning("No texture found");
		return false;
	}
	/// Are we using alpha? Not in jpeg but let's be careful
	int mode = (textureSurface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;

	/// Wrapping and filtering options
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	/// Load the texture data from the SDL_Surface to the GPU memmory
	glTexImage2D(GL_TEXTURE_2D, 0, mode, textureSurface->w, textureSurface->h, 0, mode, GL_UNSIGNED_BYTE, textureSurface->pixels);
	/// Release the memory
	SDL_FreeSurface(textureSurface); /// let go of the memory
	
	return true;
}

//TODO
void Texture::Unload(){
}

