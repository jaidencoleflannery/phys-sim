#include <glad/glad.h>

#include "context.hpp"

namespace graphics {

	bool context_init(GfxProcLoader loader) {
		return (!gladLoadGLLoader(loader));
	}

}

