#version 330 core
layout (location = 0) in vec3 Position;

out vec3 texCoords;

uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;

void main() {
    texCoords = Position;
    gl_Position = projectionMatrix * viewMatrix * vec4(Position, 1.0);
}  