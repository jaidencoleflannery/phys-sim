#pragma once

namespace graphics {

	using GfxProcLoader = void *(*)(const char *name);

	bool context_init(GfxProcLoader loader);

}

