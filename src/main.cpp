#include <string>
#include <cstdlib>
#include <glad/glad.h>
#include <glfw/glfw3.h>

#include "types/numbers.hpp"
#include "platform/window.hpp"
#include "graphics/context.hpp"
#include "graphics/mesh.hpp"
#include "graphics/shaders.hpp"

static bool render(GLFWwindow *window, u32 vao, u32 program);
static bool validate_shader(u32 shader);
static bool validate_program(u32 program);
static bool read_file(const std::string &path, std::string *string_buffer);
static void process_input(GLFWwindow *window);

int main(void) {
	struct GLFWwindow window = NULL;
	if(!platform::window_init(800, 600, &window))
		return EXIT_FAILURE;

	if(!graphics::context_init(platform::window_resolve_address))
		return EXIT_FAILURE;

	float vertices[] = {
			+0.0f, +0.5f, +0.0f,
			-0.5f, -0.5f, +0.0f,
			+0.5f, -0.5f, +0.0f
		};

	u32 vao;
	if(!graphics::mesh_create(&vao, vertices, sizeof(vertices)))
		return EXIT_FAILURE;

	u32 program;
	if(!graphics::shaders_init(&program))
		return EXIT_FAILURE;

	render()
	
	return EXIT_SUCCESS;
}

static bool render(GLFWwindow *window, u32 vao, u32 program) {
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

static void process_input(GLFWwindow *window) {
	if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

