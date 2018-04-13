#version 330 core

struct Material{
	sampler2D diffuseMap;
};

in vec2 texCoords;

uniform Material material;

out vec4 fragColor;

void main(){
	fragColor = vec4(texture(material.diffuseMap, texCoords));
}