#version 330 core

in vec4 vVertex;
out vec2 TexCoords;

uniform mat4 projection;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;

void main(){
	TexCoords = vVertex.xy + vec2(0.5,0.5);
	//Flip the y
	TexCoords.y = 1.0 - TexCoords.y;
	mat4 modelViewMatrix = viewMatrix * modelMatrix;
    gl_Position =  projection * modelViewMatrix * vVertex;
}