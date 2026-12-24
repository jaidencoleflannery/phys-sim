#include <iostream>
#include <string>
#include <glfw/glfw3.h>

#include "types/numbers.hpp"

namespace platform {

	static bool create_window(u16 width, u16 height, std::string title, GLFWwindow **window);

	bool window_init(u32 width, u32 height, GLFWwindow **window) {
		if(window != NULL) {
			std::cout << __PRETTY_FUNCTION__ << ": Failure, provided GLFW window object was not NULL." << std::endl;
			return false;
		}

		if(!create_window(width, height, "OpenGL Window", window))
			return false;

		return true;
	}

	void *window_resolve_address(const char *name) {
		return (void *)glfwGetProcAddress(name);
	}

	static bool create_window(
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
			std::cout << __PRETTY_FUNCTION__ << "Failure, could not create GLFW window object." << std::endl;
			glfwTerminate();
			return false;
		}

		glfwMakeContextCurrent(*window);
		return true;
	}

}

