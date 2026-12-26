#version 330 core

layout (location = 0) in vec3  inPos;
layout (location = 1) in ivec4 inColor;
layout (location = 2) in vec2 inTextureCoord;

out vec4 vertexColor;
out vec2 fragCoord;
out vec2 textureCoord;

uniform mat4 uTransform;

void main() {
	vertexColor = vec4(inColor / 255.0f);

	gl_Position = uTransform * vec4(inPos, 1.0);
	fragCoord = vec2(inPos.xy);
	textureCoord = inTextureCoord;
}

