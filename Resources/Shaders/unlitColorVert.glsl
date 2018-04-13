#version 330 core

in vec4 vVertex;
in vec4 vNormal;
in vec2 vTexture;

uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;

void main(){
	gl_Position =  projectionMatrix * viewMatrix * modelMatrix * vVertex;
}