#version 330 core

in vec4 vertexColor;
in vec2 textureCoord;

out vec4 FragColor;

uniform float uTime;
uniform sampler2D uTextureWall;
uniform sampler2D uTextureFace;

// https://gist.github.com/mairod/a75e7b44f68110e1576d77419d608786
vec3 hueShift(vec3 color, float angle) {
	const vec3 k = vec3(0.57735, 0.57735, 0.57735);
	
	float cosAngle = cos(angle);

	return vec3(color * cosAngle + cross(k, color) * sin(angle) + k * dot(k, color) * (1.0 - cosAngle));
}

void main() {
	// vec3 clr = cos(a) - sin(a) + sin(a) * ()
	// float multS = (sin(uTime) / 2.0) * 0.6 + 0.5;
	// float multC = (cos(uTime) / 2.0) * 0.6 + 0.5;
	// FragColor = vec4(hueShift(vertexColor.rgb, uTime), vertexColor.a);
	// FragColor = vec4(vertexColor.r, vertexColor.g, vertexColor.ba);
		
	FragColor = mix(
			texture(uTextureWall, textureCoord),
			texture(uTextureFace, textureCoord * -1),
			0.4
	);
// FragColor = texture(uTextureFace, textureCoord);
		// * vec4(hueShift(vertexColor.rgb, uTime), vertexColor.a);
}
