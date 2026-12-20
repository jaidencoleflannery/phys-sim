#include <iostream>
#include <string>
#include <cstdlib>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

static bool init_window(
	int width,
	int height,
	std::string title,
	GLFWwindow *window
);

static bool init_opengl();

int main(void) {
	GLFWwindow *window;
	if(!init_window(800, 600, "OpenGL Window", window)
	|| !init_opengl())
		return EXIT_FAILURE;

	std::cout << (const char *)glGetString(GL_VERSION) << std::endl;

	while(!glfwWindowShouldClose(window)) {
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return EXIT_SUCCESS;
}

static bool init_window(
	int width,
	int height,
	std::string title,
	GLFWwindow *window
) {
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

	window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
	glfwMakeContextCurrent(window);	

	return true;
}

static bool init_opengl() {
	if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		return false;

	return true;
}

