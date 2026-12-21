#version 330 core

layout (location = 0) in vec3  inPos;
layout (location = 1) in ivec4 inColor;

out vec4 vertexColor;
out vec2 fragCoord;

void main() {
	vertexColor = vec4(inColor / 255);

	gl_Position = vec4(inPos.x, inPos.y, inPos.z, 1.0);
	fragCoord = vec2(inPos.x, inPos.y);
}

