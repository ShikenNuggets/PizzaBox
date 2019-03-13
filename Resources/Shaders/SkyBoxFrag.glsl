#version 330 core

in vec3 texCoords;
out vec4 fragColor;

uniform samplerCube skybox;

uniform vec4 fogColor;

const float lowerLimit = 0.0;
const float upperLimit = 300.0;

void main() {    
    vec4 finalColor = texture(skybox, texCoords);

	float factor = (texCoords.y - lowerLimit) / (upperLimit - lowerLimit);
	factor = clamp(factor, 0.0, 1.0);
	fragColor = mix(fogColor, finalColor, factor);
}