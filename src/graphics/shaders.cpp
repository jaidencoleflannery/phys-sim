#include <iostream>
#include <string>
#include <glfw/glfw3.h>

#include "core/logging.hpp"
#include "types/numbers.hpp"
#include "core/file.hpp"

namespace graphics {

	static bool validate_shader(u32 shader);
	static bool validate_program(u32 shader);

	bool shaders_init(u32 *program) {
		std::string vertex_string;
		if(!file::read_file("shaders/triangle.vert", &vertex_string)
		|| vertex_string.empty())
			return false;

		std::string frag_string;
		if(!file::read_file("shaders/triangle.frag", &frag_string)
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

}

