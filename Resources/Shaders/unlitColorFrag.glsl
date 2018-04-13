#version 330 core

uniform vec4 materialColor;

out vec4 fragColor;

void main(){
	fragColor = materialColor;
}