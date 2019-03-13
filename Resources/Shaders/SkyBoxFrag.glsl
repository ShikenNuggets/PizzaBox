#version 330 core

in vec3 texCoords;
out vec4 fragColor;

uniform samplerCube skybox;

vec3 fogColor = vec3(0.5444, 0.62, 0.69);

const float lowerLimit = 0.0;
const float upperLimit = 300.0;

void main() {    
    vec4 finalColor = texture(skybox, texCoords);

	float factor = (texCoords.y - lowerLimit) / (upperLimit - lowerLimit);
	factor = clamp(factor, 0.0, 1.0);
	fragColor = mix(vec4(fogColor, 1.0), finalColor, factor);
}