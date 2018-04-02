#version 330 core

in vec4 vVertex;
in vec4 vNormal;
in vec2 vTexture;

uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;
uniform vec3 materialColor;

out vec3 color;

void main(){
	color = materialColor;
	gl_Position =  projectionMatrix * viewMatrix * modelMatrix * vVertex;
}