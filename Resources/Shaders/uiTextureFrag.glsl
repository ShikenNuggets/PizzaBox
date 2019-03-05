#version 330 core

in vec2 TexCoords;

out vec4 fragColor;
vec4 color;
uniform sampler2D text;
uniform float transparency;
void main(){    
	
    color = texture(text, TexCoords);
	color.w = color.w * transparency;
	
	fragColor = color;
}