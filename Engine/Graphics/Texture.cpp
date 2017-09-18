#include "Texture.h"

#include <glew.h>

using namespace Vault;

<<<<<<< HEAD
Texture::Texture() {} //do not use this constructor
Texture::Texture(std::string filename) {}
Texture::Texture(int id_) {
=======
Texture::Texture(std::string filename){}

Texture::Texture(int id_){
>>>>>>> 48fee56357b3c66e716c922cb111f273eb9a73f9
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
		int id = TextureLoader.getTexture(ext, new FileInputStream(new File("./res/texture/" + filename)));

		return id;
	}
	catch(Exception e)
	*/
	return 1;
}
