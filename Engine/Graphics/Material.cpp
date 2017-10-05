#include "Material.h"

using namespace Vault;

Material::Material(Texture texture_, Vector3 color_) : texture(texture_), color(color_){
}

Material::~Material(){}
Texture Material::GetTexture() { 
	return texture;
}

void Material::SetTexture(Texture texture_) { 
	texture = texture_;
}

Vector3 Material::GetColor() { 
	return color;
}

void Material::SetColor(Vector3 color_){
	color = color_;
}