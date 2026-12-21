#include "types.h"
#include <stdio.h>
#include <string.h>

#define GLAD_GL_IMPLEMENTATION
#include "libs/gl.h"
#include <GL/gl.h>
#include <GLFW/glfw3.h>

#define SHADER_PATH "./shaders/"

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
	Point point;
	RGBA   color;
} Vertex;

char* readFile(const char* filename);
void processInput(GLFWwindow* window);
void viewportSizeUpdate(GLFWwindow* window, int width, int height);

uint32 shaderProgramCreate(const char* vert, const char* frag);
uint32 shaderProgramVertexCreate(const char* filename);
uint32 shaderProgramFragmentCreate(const char* filename);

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

	GLFWwindow* window = glfwCreateWindow(600, 60, "Learn OpenGl", NULL, NULL);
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
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glfwSetFramebufferSizeCallback(window, viewportSizeUpdate);

	float rw = 0.8f;
	float rh = 0.4f;

	Vertex vertices[] = {
		// RBG Triangle
		{{-0.5f, -0.5f,  0.0f}, HEXtoRGBA(0xFF0000FF)}, // Left
		{{ 0.5f, -0.5f,  0.0f}, HEXtoRGBA(0x00FF00FF)}, // Right
		{{ 0.0f,  0.5f,  0.0f}, HEXtoRGBA(0x0000FFFF)}, // Top

		// Rectangle
		// {{-rw, -rh, 0.0f}, HEXtoRGBA(0xFF0000FF)},
		// {{+rw, -rh, 0.0f}, HEXtoRGBA(0x0000FFFF)},
		// {{-rw, +rh, 0.0f}, HEXtoRGBA(0x00FF00FF)},
		//
		// {{  0, -rh-0.2, 0.0f}, HEXtoRGBA(0x00FFFF50)},
		// {{+rw, +rh, 0.0f}, HEXtoRGBA(0xFF00FFFF)},
	};

	uint32 faces[] = {
		0, 1, 2,
		// 0, 3, 4,
	};


	// RGBA_debug(HEXtoRGBA(0x00FFFF00));
	
	uint32 VAO, VBO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(faces), faces, GL_STATIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribIPointer(1, 4, GL_UNSIGNED_BYTE, sizeof(Vertex), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	uint32 shaderProgram = shaderProgramCreate("base.vert", "base.frag");

	// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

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
		glClear(GL_COLOR_BUFFER_BIT);
		}


		float time = glfwGetTime();
		glUseProgram(shaderProgram);
		glUniform1f(glGetUniformLocation(shaderProgram, "uTime"), time);

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);
		// glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);
		// glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)3);
		glDrawArrays(GL_TRIANGLES, 3, 3);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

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
