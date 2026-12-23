#include <glad/glad.h>

#include "types/numbers.hpp"

namespace graphics {

	static bool mesh_create(u32 *vao_buffer, float vertices[], u32 vertex_count) {	
		glGenVertexArrays(1, vao_buffer);
		glBindVertexArray(*vao_buffer);

		u32 vbo;
		glGenBuffers(1, &vbo);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, vertex_count, vertices, GL_DYNAMIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, (3 * sizeof(float)), (void *)0);
		glEnableVertexAttribArray(0);

		return true;
	}

}

