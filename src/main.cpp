#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdint>
#include <fstream>
#include <sstream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

typedef int32_t i32;
typedef int16_t i16;
typedef int8_t i8;

typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t u8;

static bool init_opengl();
static bool init_triangle(u32 *vao_buffer);
static bool init_shaders(u32 *program);
static bool validate_shader(u32 shader);
static bool validate_program(u32 program);
static bool run_process(GLFWwindow *window, u32 vao, u32 program);
static bool read_file(const std::string &path, std::string *string_buffer);
static bool init_window(u16 width, u16 height, std::string title, GLFWwindow **window);
void process_input(GLFWwindow *window);

int main(void) {
	GLFWwindow *window = NULL;
	if(!init_window(800, 600, "OpenGL Window", &window)
	|| !init_opengl())
		return EXIT_FAILURE;

	u32 vao;
	if(!init_triangle(&vao))
		return EXIT_FAILURE;

	u32 program;
	if(!init_shaders(&program))
		return EXIT_FAILURE;
	
	if(!run_process(window, vao, program))
		return EXIT_FAILURE;
	
	return EXIT_SUCCESS;
}

static bool init_window(
	u16 width,
	u16 height,
	std::string title,
	GLFWwindow **window
) {
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

	*window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
	if(!*window) {
		std::cout << "Failure, could not initialize window object." << std::endl;
		glfwTerminate();

		return false;
	}

	glfwMakeContextCurrent(*window);

	return true;
}

static bool init_opengl() {
	if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		return false;

	return true;
}

static bool run_process(GLFWwindow *window, u32 vao, u32 program) {
	while(!glfwWindowShouldClose(window)) {
		process_input(window);

		glUseProgram(program);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	
		glBindVertexArray(vao);
		glDrawArrays(GL_TRIANGLES, 0, 3);	
	
		glfwPollEvents();
		glfwSwapBuffers(window);
	}

	glfwTerminate();

	return true;
}

static bool init_triangle(u32 *vao_buffer) {
	float vertices[] = {
		+0.0f, +0.5f, +0.0f,
		-0.5f, -0.5f, +0.0f,
		+0.5f, -0.5f, +0.0f
	};

	glGenVertexArrays(1, vao_buffer);
	glBindVertexArray(*vao_buffer);

	u32 vbo;
	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, (3 * sizeof(float)), (void *)0);
	glEnableVertexAttribArray(0);

	return true;
}

static bool init_shaders(u32 *program) {
	std::string vertex_string;
	if(!read_file("shaders/triangle.vert", &vertex_string)
	|| vertex_string.empty())
		return false;

	std::string frag_string;
	if(!read_file("shaders/triangle.frag", &frag_string)
	|| frag_string.empty())
		return false;

	const char *vertex_src = vertex_string.c_str();
	const char *frag_src = frag_string.c_str();

	u32 vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vertex_src, NULL);
	glCompileShader(vertex);
	validate_shader(vertex);

	u32 frag = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(frag, 1, &frag_src, NULL);
	glCompileShader(frag);
	validate_shader(frag);

	*program = glCreateProgram();
	glAttachShader(*program, vertex);
	glAttachShader(*program, frag);

	glLinkProgram(*program);
	validate_program(*program);

	glDeleteShader(vertex);
	glDeleteShader(frag);

	return true;
}

static bool validate_shader(u32 shader) {
	i32 ok;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
	if(!ok) {
		char log[512];
		glGetShaderInfoLog(shader, sizeof(log), NULL, log);
		std::cout << "Shader compile error:\n" << log << std::endl;
		return false;
	}

	return true;
}

static bool validate_program(u32 program) {
	i32 ok;
	glGetProgramiv(program, GL_LINK_STATUS, &ok);
	if(!ok) {
		char log[512];
		glGetProgramInfoLog(program, sizeof(log), NULL, log);
		std::cout << "Shader link error:\n" << log << std::endl;
		return false;
	}

	return true;
}

static bool read_file(
	const std::string &path,
	std::string *string_buffer
) {
	std::ifstream file(path);
	if(!file.is_open()) {
		std::cout << "Failure, could not open file: " << path << std::endl;
		return false;
	}

	std::stringstream buffer;
	buffer << file.rdbuf();
	*string_buffer = buffer.str();

	return true;
}

void process_input(GLFWwindow *window) {
	if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

