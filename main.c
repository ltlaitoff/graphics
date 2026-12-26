#include "types.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <cglm/cglm.h>

#define GLAD_GL_IMPLEMENTATION
#include "libs/gl.h"
#include <GL/gl.h>
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include "libs/stb_image.h"

#define SHADER_PATH                 "./shaders/"
#define SHADER_IN_POS_INDEX         0
#define SHADER_IN_COLOR_INDEX       1
#define SHADER_IN_TEXTURE_POS_INDEX 2

#define WIDTH  800.0f
#define HEIGHT 600.0f

typedef struct {
	uint8 r;
	uint8 g;
	uint8 b;
	uint8 a;
} RGBA;

typedef struct {
	float x;
	float y;
	float z;
} Point;

typedef struct {
	float s;
	float t;
} Texture;

typedef struct {
	Point   point;
	RGBA    color;
	Texture texture;
} Vertex;

char* readFile(const char* filename);
void processInput(GLFWwindow* window);
void viewportSizeUpdate(GLFWwindow* window, int width, int height);

uint32 vao_create(Vertex vert[], size_t vertSize, uint32 faces[], size_t facesSize);

uint32 shaderProgramCreate(const char* vert, const char* frag);
uint32 shaderProgramVertexCreate(const char* filename);
uint32 shaderProgramFragmentCreate(const char* filename);

uint32 textureLoad(const char* filepath);

void shapesRGBTriangle(Vertex** vertices, size_t* vertSize, uint32** faces, size_t* facesSize);
void shapesRectangle(Vertex** vertices, size_t* vertSize, uint32** faces, size_t* facesSize);
void shapesSomeFigure(Vertex** vertices, size_t* vertSize, uint32** faces, size_t* facesSize);
void shapesTextureTriangle(Vertex** vertices, size_t* vertSize, uint32** faces, size_t* facesSize);

RGBA HEXtoRGBA(uint32 hex);
void RGBA_debug(RGBA rgba);


int main() {
	if (glfwInit() == GLFW_FALSE) {
		printf("Failed to initialize GLFW");
		return -1;
	};

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE,        GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE,             GLFW_FALSE);
	glfwWindowHint(GLFW_FOCUS_ON_SHOW,         GLFW_FALSE);

	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Learn OpenGl", NULL, NULL);
	if (window == NULL) {
		printf("Failed to create GLFW window");
		glfwTerminate();
		return -1;
	}
    glfwMakeContextCurrent(window);

	if (gladLoadGL(glfwGetProcAddress) == 0) {
		printf("Failed to initialize GLAD");
		return -1;
	}
	glEnable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glfwSetFramebufferSizeCallback(window, viewportSizeUpdate);

	Vertex vertices[] = {
		{{-0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 0.0f}},
		{{ 0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		{{ 0.5f,  0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 1.0f}},
		{{ 0.5f,  0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 1.0f}},
		{{-0.5f,  0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		{{-0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 0.0f}},

		{{-0.5f, -0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 0.0f}},
		{{ 0.5f, -0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		{{ 0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 1.0f}},
		{{ 0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 1.0f}},
		{{-0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		{{-0.5f, -0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 0.0f}},

		{{-0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		{{-0.5f,  0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 1.0f}},
		{{-0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		{{-0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		{{-0.5f, -0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 0.0f}},
		{{-0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
	
		{{ 0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		{{ 0.5f,  0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 1.0f}},
		{{ 0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		{{ 0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		{{ 0.5f, -0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 0.0f}},
		{{ 0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		
		{{-0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		{{ 0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 1.0f}},
		{{ 0.5f, -0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		{{ 0.5f, -0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		{{-0.5f, -0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 0.0f}},
		{{-0.5f, -0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		
		{{-0.5f,  0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}},
		{{ 0.5f,  0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 1.0f}},
		{{ 0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		{{ 0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {1.0f, 0.0f}},
		{{-0.5f,  0.5f,  0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 0.0f}},
		{{-0.5f,  0.5f, -0.5f}, HEXtoRGBA(0xFFFFFFFF), {0.0f, 1.0f}}
	};

	vec3 cubePositions[] = {
		{ 0.0f,  0.0f,  0.0f },
		{ 2.0f,  5.0f, -15.0f},
		{-1.5f, -2.2f, -2.5f },
		{-3.8f, -2.0f, -12.3f},
		{ 2.4f, -0.4f, -3.5f },
		{-1.7f,  3.0f, -7.5f },
		{ 1.3f, -2.0f, -2.5f },
		{ 1.5f,  2.0f, -2.5f },
		{ 1.5f,  0.2f, -1.5f },
		{-1.3f,  1.0f, -1.5f }
	};

	// Vertex* vertices  = NULL;
	uint32* faces     = NULL;
	size_t  vertSize  = 0xCD;
	size_t  facesSize = 0xCD;
	// shapesTextureTriangle(&vertices, &vertSize, &faces, &facesSize);

	uint32 VAO = vao_create(vertices, vertSize, faces, facesSize);
	uint32 shaderProgram = shaderProgramCreate("base.vert", "base.frag");

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	uint32 textureWall = textureLoad("./models/wall.jpg");
	uint32 textureFace = textureLoad("./models/awesomeface.png");

	// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	mat4 view = GLM_MAT4_IDENTITY_INIT;
	glm_translate(view, (vec3){0.0f, 0.0f, -3.0f});

	mat4 projection = GLM_MAT4_IDENTITY_INIT;
	glm_perspective(glm_rad(45.0f), WIDTH/HEIGHT, 0.1f, 100.0f, projection);

	while (!glfwWindowShouldClose(window)) {
		processInput(window);

		{
		RGBA clr = HEXtoRGBA(0x000000FF);
		glClearColor(
				(float)clr.r / 255, 
				(float)clr.g / 255, 
				(float)clr.b / 255, 
				(float)clr.a / 255
				);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		}

		float time = glfwGetTime();

		glUseProgram(shaderProgram);
		glUniform1f(glGetUniformLocation(shaderProgram, "uTime"), time);
		glUniform1i(glGetUniformLocation(shaderProgram, "uTextureWall"), 0);
		glUniform1i(glGetUniformLocation(shaderProgram, "uTextureFace"), 1);
	
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, (float*)view);
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, (float*)projection);
		uint32 uModelLocation = glGetUniformLocation(shaderProgram, "model");

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, textureWall);

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, textureFace);

		glBindVertexArray(VAO);
		for (uint i = 0; i < 10; i++) {
			mat4 model = GLM_MAT4_IDENTITY_INIT;
			glm_translate(model, cubePositions[i]);
			glm_rotate(model, glm_rad(20.0f * i), (vec3){0.6f, 0.4f, 0.0f});
			glUniformMatrix4fv(uModelLocation, 1, GL_FALSE, (float*)model);

			glDrawArrays(GL_TRIANGLES, 0, 36);
		}
		// glDrawElements(GL_TRIANGLES, facesSize, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	// free(vertices);
	free(faces);
	glfwTerminate();
	printf("\n");
	return 0;
}

RGBA HEXtoRGBA(uint32 hex) {
	RGBA rgba;

	rgba.r = (hex >> 24) & 0xFF;
	rgba.g = (hex >> 16)  & 0xFF;
	rgba.b = (hex >> 8)  & 0xFF;
	rgba.a = (hex >> 0)  & 0xFF;

	return rgba;
}

// Shader program

uint32 shaderProgramCreate(const char* vert, const char* frag) {
	char vertPath[256];
	snprintf(vertPath, sizeof(vertPath), SHADER_PATH "%s", vert);
	char fragPath[256];
	snprintf(fragPath, sizeof(fragPath), SHADER_PATH "%s", frag);

	uint32 vertexShader = shaderProgramVertexCreate(vertPath);
	uint32 fragmentShader = shaderProgramFragmentCreate(fragPath);
	
	uint32 shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	int success;
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if(!success) {
		char infoLog[512];
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		fprintf(stderr, "Shader program link error: %s", infoLog);
	}
	

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	return shaderProgram;
}

uint32 shaderProgramVertexCreate(const char* filename) {
	char* vertexShaderSource = readFile(filename);

	// FIX: Fix this hack
	const char* a = vertexShaderSource; 

	uint32 vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &a, NULL);
	glCompileShader(vertexShader);
	free(vertexShaderSource);

	int success;
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		char infoLog[512];
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		fprintf(stderr, "Vertex shader compilation error: %s", infoLog);
	}

	return vertexShader;
}

uint32 shaderProgramFragmentCreate(const char* filename) {
	char* fragmentShaderSource = readFile(filename);
	// FIX: Fix this hack
	const char* a = fragmentShaderSource; 

	uint32 fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &a, NULL);
	glCompileShader(fragmentShader);
	free(fragmentShaderSource);

	int success;
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		char infoLog[512];
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		fprintf(stderr, "Vertex shader compilation error: %s", infoLog);
	}

	return fragmentShader;
}

char* readFile(const char* filename) {
	FILE* f = fopen(filename, "r");

	fseek(f, 0, SEEK_END); 
	int size = ftell(f);
	fseek(f, 0, SEEK_SET);

	char* fcontent = malloc(size);
	memset(fcontent, 0xCD, size);
	fread(fcontent, 1, size, f);
	fclose(f);
	fcontent[size] = '\0';

	return fcontent;
}


void viewportSizeUpdate(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		printf("Exiting...");
		glfwSetWindowShouldClose(window, 1);
	}
}

void RGBA_debug(RGBA rgba) {
	printf("(%d, %d, %d, %d)", rgba.r, rgba.g, rgba.b, rgba.a);
}

uint32 vao_create(
	Vertex vert[], size_t vertSize, 
	uint32 faces[], size_t facesSize
) {
	uint32 VAO, VBO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, facesSize * sizeof(uint32), faces, GL_STATIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertSize * sizeof(Vertex), vert, GL_STATIC_DRAW);

	glVertexAttribPointer(SHADER_IN_POS_INDEX, 
		3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0
	);
	glEnableVertexAttribArray(SHADER_IN_POS_INDEX);

	glVertexAttribIPointer(SHADER_IN_COLOR_INDEX, 
		4, GL_UNSIGNED_BYTE, sizeof(Vertex), (void*)(sizeof(Point))
	);
	glEnableVertexAttribArray(SHADER_IN_COLOR_INDEX);

	glVertexAttribPointer(SHADER_IN_TEXTURE_POS_INDEX, 
		2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(Point) + sizeof(RGBA))
	);
	glEnableVertexAttribArray(SHADER_IN_TEXTURE_POS_INDEX);

	return VAO;
}

uint32 textureLoad(const char* filepath) {
	uint32 texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);

	int textureWidth, textureHeight, textureChannels;
	// stbi_set_flip_vertically_on_load(1);
	unsigned char *textureData = stbi_load(
		filepath,	 &textureWidth, &textureHeight, &textureChannels, 0
	);
	
	uint32 internalFormat;
	assert(
		textureChannels == 3 || textureChannels == 4 
		/* Only RGB and RGBA are supported */ 
	);
	switch (textureChannels) {
		case 3:
			internalFormat = GL_RGB;
		break;
		case 4:
			internalFormat = GL_RGBA;
		break;
	}

	if (textureData) {
		glTexImage2D(
			GL_TEXTURE_2D, 0, GL_RGB, textureWidth, textureHeight, 
			0, internalFormat, GL_UNSIGNED_BYTE, textureData
		);
		glGenerateMipmap(GL_TEXTURE_2D);
	} else {
		printf("Error with loading texture image");
	}

	stbi_image_free(textureData);

	return texture;
}


// void shapesRGBTriangle(
// 	Vertex** vertices, size_t* vertSize, 
// 	uint32** faces, size_t* facesSize
// ) {
// 	Vertex localVertices[] = {
// 		{{-0.5f, -0.5f,  0.0f}, HEXtoRGBA(0xFF0000FF)}, // Left
// 		{{ 0.5f, -0.5f,  0.0f}, HEXtoRGBA(0x00FF00FF)}, // Right
// 		{{ 0.0f,  0.5f,  0.0f}, HEXtoRGBA(0x0000FFFF)}, // Top
// 	};
// 	uint32 localFaces[] = {
// 		0, 1, 2,
// 	};
//
// 	*vertSize  = sizeof(localVertices) / sizeof(Vertex);
// 	*facesSize = sizeof(localFaces)    / sizeof(uint32);
// 	*vertices  = malloc(sizeof(Vertex) * *vertSize);
// 	*faces     = malloc(sizeof(uint32) * *facesSize);
//
// 	for(size_t i = 0; i < *vertSize; i++) {
// 		(*vertices)[i] = localVertices[i];
// 	}
//
// 	for(size_t i = 0; i < *facesSize; i++) {
// 		(*faces)[i] = localFaces[i];
// 	}
// }

void shapesTextureTriangle(
	Vertex** vertices, size_t* vertSize, 
	uint32** faces, size_t* facesSize
) {
	Vertex localVertices[] = {
		{{-0.5f, -0.5f,  0.0f}, HEXtoRGBA(0xFF0000FF), {0.0f, 0.0f}}, // Left
		{{ 0.5f, -0.5f,  0.0f}, HEXtoRGBA(0x00FF00FF), {1.0f, 0.0f}}, // Right
		{{ 0.0f,  0.5f,  0.0f}, HEXtoRGBA(0x0000FFFF), {0.5f, 1.0f}}, // Top
	};
	uint32 localFaces[] = {
		0, 1, 2,
	};

	*vertSize  = sizeof(localVertices) / sizeof(Vertex);
	*facesSize = sizeof(localFaces)    / sizeof(uint32);
	*vertices  = malloc(sizeof(Vertex) * *vertSize);
	*faces     = malloc(sizeof(uint32) * *facesSize);
	
	for(size_t i = 0; i < *vertSize; i++) {
		(*vertices)[i] = localVertices[i];
	}

	for(size_t i = 0; i < *facesSize; i++) {
		(*faces)[i] = localFaces[i];
	}
}

// void shapesRectangle(
// 	Vertex** vertices, size_t* vertSize, 
// 	uint32** faces, size_t* facesSize
// ) {
// 	float rw = 0.8f;
// 	float rh = 0.4f;
//
// 	Vertex localVertices[] = {
// 		{{-rw, -rh, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // Bottom left
// 		{{+rw, -rh, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // Bottom right
// 		{{-rw, +rh, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // Top    left
// 		{{+rw, +rh, 0.0f}, HEXtoRGBA(0xFF00FFFF)}, // Top    right
// 	};
//
// 	uint32 localFaces[] = {
// 		0, 1, 2,
// 		1, 2, 3,
// 	};
//
// 	*vertSize  = sizeof(localVertices) / sizeof(Vertex);
// 	*facesSize = sizeof(localFaces)    / sizeof(uint32);
// 	*vertices  = malloc(sizeof(Vertex) * *vertSize);
// 	*faces     = malloc(sizeof(uint32) * *facesSize);
//
// 	for(size_t i = 0; i < *vertSize; i++) {
// 		(*vertices)[i] = localVertices[i];
// 	}
//
// 	for(size_t i = 0; i < *facesSize; i++) {
// 		(*faces)[i] = localFaces[i];
// 	}
// }

// void shapesSomeFigure(
// 	Vertex** vertices, size_t* vertSize, 
// 	uint32** faces, size_t* facesSize
// ) {
// 	const int WIDTH = 10;
// 	const int HEIGHT = 10;
//
// 	float rw = 0.8f;
// 	float rh = 0.4f;
//
// // Each triangle owns its 3 vertices (copies of the shared points),
// 	// so every triangle can be colored R, G, B independently.
// 	Vertex localVertices[] = {
// 		// T0: A1 A2 A0
// 		{{ 5.0f,  5.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, //  0: A1
// 		{{ 3.0f,  8.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, //  1: A2
// 		{{ 0.0f,  6.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, //  2: A0
//
// 		// T1: A1 A3 A0
// 		{{ 5.0f,  5.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, //  3: A1
// 		{{ 6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, //  4: A3
// 		{{ 0.0f,  6.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, //  5: A0
//
// 		// T2: A7 A3 A0
// 		{{ 0.0f,  2.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, //  6: A7
// 		{{ 6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, //  7: A3
// 		{{ 0.0f,  6.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, //  8: A0
//
// 		// T3: A7 A3 A6
// 		{{ 0.0f,  2.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, //  9: A7
// 		{{ 6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 10: A3
// 		{{ 2.0f,  0.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 11: A6
//
// 		// T4: A8 A3 A5
// 		{{ 0.0f, -2.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 12: A8
// 		{{ 6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 13: A3
// 		{{ 0.0f, -7.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 14: A5
//
// 		// T5: A8 A3 A6
// 		{{ 0.0f, -2.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 15: A8
// 		{{ 6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 16: A3
// 		{{ 2.0f,  0.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 17: A6
//
// 		// T6: A5 A3 A4
// 		{{ 0.0f, -7.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 18: A5
// 		{{ 6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 19: A3
// 		{{ 2.0f, -6.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 20: A4
//
// 		// T7: B1 B2 A0
// 		{{-5.0f,  5.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 21: B1
// 		{{-3.0f,  8.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 22: B2
// 		{{ 0.0f,  6.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 23: A0
//
// 		// T8: B1 B3 A0
// 		{{-5.0f,  5.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 24: B1
// 		{{-6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 25: B3
// 		{{ 0.0f,  6.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 26: A0
//
// 		// T9: A7 B3 A0
// 		{{ 0.0f,  2.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 27: A7
// 		{{-6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 28: B3
// 		{{ 0.0f,  6.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 29: A0
//
// 		// T10: A7 B3 B6
// 		{{ 0.0f,  2.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 30: A7
// 		{{-6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 31: B3
// 		{{-2.0f,  0.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 32: B6
//
// 		// T11: A8 B3 A5
// 		{{ 0.0f, -2.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 33: A8
// 		{{-6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 34: B3
// 		{{ 0.0f, -7.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 35: A5
//
// 		// T12: A8 B3 B6
// 		{{ 0.0f, -2.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 36: A8
// 		{{-6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 37: B3
// 		{{-2.0f,  0.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 38: B6
//
// 		// T13: A5 B3 B4
// 		{{ 0.0f, -7.0f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 39: A5
// 		{{-6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 40: B3
// 		{{-2.0f, -6.0f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 41: B4
//
// 		// T14: small test triangle
// 		{{-0.5f, -0.5f, 0.0f}, HEXtoRGBA(0xFF0000FF)}, // 42: Left
// 		{{ 0.5f, -0.5f, 0.0f}, HEXtoRGBA(0x00FF00FF)}, // 43: Right
// 		{{ 0.0f,  0.5f, 0.0f}, HEXtoRGBA(0x0000FFFF)}, // 44: Top
// 	};
//
// 	uint32 localFaces[] = {
// 		// Original triangles
// 		 0,  1,  2, // T0:  A1 A2 A0
// 		 3,  4,  5, // T1:  A1 A3 A0
// 		 6,  7,  8, // T2:  A7 A3 A0
// 		 9, 10, 11, // T3:  A7 A3 A6
// 		12, 13, 14, // T4:  A8 A3 A5
// 		15, 16, 17, // T5:  A8 A3 A6
// 		18, 19, 20, // T6:  A5 A3 A4
//
// 		// Mirrored triangles
// 		21, 22, 23, // T7:  B1 B2 A0
// 		24, 25, 26, // T8:  B1 B3 A0
// 		27, 28, 29, // T9:  A7 B3 A0
// 		30, 31, 32, // T10: A7 B3 B6
// 		33, 34, 35, // T11: A8 B3 A5
// 		36, 37, 38, // T12: A8 B3 B6
// 		39, 40, 41, // T13: A5 B3 B4
//
// 		42, 43, 44, // T14: test triangle
// 	};
//
// 	// Vertex localVertices[] = {
// 	// 	// Original points
// 	// 	{{ 0.0f,  6.0f, 0.0f}, HEXtoRGBA(0xFFE066FF)}, //  0: A0 yellow
// 	// 	{{ 5.0f,  5.0f, 0.0f}, HEXtoRGBA(0xFF6B6BFF)}, //  1: A1 coral
// 	// 	{{ 3.0f,  8.0f, 0.0f}, HEXtoRGBA(0xF72585FF)}, //  2: A2 pink
// 	// 	{{ 6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x4361EEFF)}, //  3: A3 blue
// 	// 	{{ 2.0f, -6.0f, 0.0f}, HEXtoRGBA(0x4CC9F0FF)}, //  4: A4 cyan
// 	// 	{{ 0.0f, -7.0f, 0.0f}, HEXtoRGBA(0x7209B7FF)}, //  5: A5 purple
// 	// 	{{ 2.0f,  0.0f, 0.0f}, HEXtoRGBA(0xF8F9FAFF)}, //  6: A6 white
// 	// 	{{ 0.0f,  2.0f, 0.0f}, HEXtoRGBA(0x3A0CA3FF)}, //  7: A7 indigo
// 	// 	{{ 0.0f, -2.0f, 0.0f}, HEXtoRGBA(0x06D6A0FF)}, //  8: A8 teal
// 	//
// 	// 	// Mirrored points (x -> -x), same colors as the originals
// 	// 	{{-5.0f,  5.0f, 0.0f}, HEXtoRGBA(0xFF6B6BFF)}, //  9: B1 coral
// 	// 	{{-3.0f,  8.0f, 0.0f}, HEXtoRGBA(0xF72585FF)}, // 10: B2 pink
// 	// 	{{-6.0f,  0.0f, 0.0f}, HEXtoRGBA(0x4361EEFF)}, // 11: B3 blue
// 	// 	{{-2.0f, -6.0f, 0.0f}, HEXtoRGBA(0x4CC9F0FF)}, // 12: B4 cyan
// 	// 	{{-2.0f,  0.0f, 0.0f}, HEXtoRGBA(0xF8F9FAFF)}, // 13: B6 white													  
// 	// 	{{-0.5f, -0.5f,  0.0f}, HEXtoRGBA(0xFF0000FF)}, // Left
// 	// 	{{ 0.5f, -0.5f,  0.0f}, HEXtoRGBA(0x00FF00FF)}, // Right
// 	// 	{{ 0.0f,  0.5f,  0.0f}, HEXtoRGBA(0x0000FFFF)}, // Top
// 	// };
// 	//
// 	// uint32 localFaces[] = {
// 	// 	// Original triangles
// 	// 	1,  2,  0, // A1 A2 A0
// 	// 	1,  3,  0, // A1 A3 A0
// 	// 	7,  3,  0, // A7 A3 A0
// 	// 	7,  3,  6, // A7 A3 A6
// 	// 	8,  3,  5, // A8 A3 A5
// 	// 	8,  3,  6, // A8 A3 A6
// 	// 	5,  3,  4, // A5 A3 A4
// 	//
// 	// 	// Mirrored triangles
// 	// 	9, 10,  0, // B1 B2 A0
// 	// 	9, 11,  0, // B1 B3 A0
// 	// 	7, 11,  0, // A7 B3 A0
// 	// 	7, 11, 13, // A7 B3 B6
// 	// 	8, 11,  5, // A8 B3 A5
// 	// 	8, 11, 13, // A8 B3 B6
// 	// 	5, 11, 12, // A5 B3 B4
// 	//
// 	// 	14, 15, 16,
// 	// };
//
// 	*vertSize  = sizeof(localVertices) / sizeof(Vertex);
// 	*facesSize = sizeof(localFaces)    / sizeof(uint32);
// 	*vertices  = malloc(sizeof(Vertex) * *vertSize);
// 	*faces     = malloc(sizeof(uint32) * *facesSize);
//
// 	for(size_t i = 0; i < *vertSize; i++) {
// 		(*vertices)[i] = (Vertex){
// 			{
// 				localVertices[i].point.x / WIDTH,
// 				localVertices[i].point.y / HEIGHT,
// 				localVertices[i].point.z,
// 			},
// 			localVertices[i].color,
// 		};
// 	}
//
// 	for(size_t i = 0; i < *facesSize; i++) {
// 		(*faces)[i] = localFaces[i];
// 	}
// }
