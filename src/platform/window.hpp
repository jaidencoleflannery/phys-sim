#pragma once

#include <glfw/glfw3.h>

#include "types/numbers.hpp"

namespace platform {

	bool window_init(u32 width, u32 height, GLFWwindow **window);
	void *window_resolve_address(const char *name);

}

