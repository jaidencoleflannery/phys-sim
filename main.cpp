#include <cstdlib>
#include <GLFW/glfw3.h>

int main(void) {
	glfwInit();

	GLFWwindow *window = glfwCreateWindow(800, 600, "OpenGL Project", NULL, NULL);
	glfwMakeContextCurrent(window);

	while(!glfwWindowShouldClose(window)) {
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return EXIT_SUCCESS;
}

