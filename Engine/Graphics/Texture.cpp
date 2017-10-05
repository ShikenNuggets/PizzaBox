#include "Texture.h"

#include <glew.h>

#include "../Core/ResourceManager.h"

using namespace Vault;

Texture::Texture(std::string filename){
}

Texture::Texture(unsigned int id_){
	id = id_;
}

Texture::~Texture(){}

void Texture::Bind(){
	glBindTexture(GL_TEXTURE_2D, id);
}

int Texture::GetID(){
	return id;
}

int Texture::LoadTexture(std::string filename){
	/*
	std::string[] splitArray = filename.split("\\.");
	std::string ext = splitArray[splitArray.length - 1];

	try {
		int id = ResourceManager.LoadTexture().getTexture(ext, new FileInputStream(new File("./res/texture/" + filename)));

		return id;
	}
	catch(Exception e)
	*/
	return 1;
}
