#version 330 core

in vec4 vVertex;

uniform mat4 projection;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;

void main(){
	mat4 modelViewMatrix = viewMatrix * modelMatrix;
    gl_Position =  projection * modelViewMatrix * vVertex;
}