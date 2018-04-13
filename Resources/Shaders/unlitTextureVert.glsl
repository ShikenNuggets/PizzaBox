#version 330 core

in vec4 vVertex;
in vec4 vNormal;
in vec2 vTexture;

out vec2 texCoords;
 
uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;

void main(){
	texCoords = vTexture;
	mat4 modelViewMatrix = viewMatrix * modelMatrix;
	vec4 eyePos = modelViewMatrix * vVertex; //Create the eye vector

	gl_Position =  projectionMatrix * modelViewMatrix * vVertex;
}