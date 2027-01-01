#include <filesystem>
#include <iostream>
#include <string>

#include <glad/gl.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <glm/glm.hpp>

#include "graphics/buffer.h"
#include "graphics/shader.h"
#include "graphics/vertex_array.h"
#include "util/util.h"

#include "gl_debug.h"
#include "physics.h"

using namespace graphics;

namespace {

// 4.5 also runs on Mesa's software renderer. The glad loader supports up to 4.6.
constexpr int kGlMajorVersion = 4;
constexpr int kGlMinorVersion = 5;

/**
 * @brief Logs which SDL call failed and why.
 * @param what name of the failed call
 * @return exit code for main()
 */
int fail(const char* what) {
	SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s failed: %s", what, SDL_GetError());
	return 1;
}

} // namespace

int main(int argc, char* argv[]) {
	(void)argc;
	(void)argv;

	initPhysics();

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		return fail("SDL_Init");
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, kGlMajorVersion);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, kGlMinorVersion);
#ifndef NDEBUG
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
#endif

	SDL_Window* window =
		SDL_CreateWindow("game", 1280, 720, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
	if (window == nullptr) {
		return fail("SDL_CreateWindow");
	}

	SDL_GLContext context = SDL_GL_CreateContext(window);
	if (context == nullptr) {
		return fail("SDL_GL_CreateContext");
	}
	if (gladLoadGL(reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress)) == 0) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Loading OpenGL functions failed");
		return 1;
	}
	SDL_Log("OpenGL %s on %s", reinterpret_cast<const char*>(glGetString(GL_VERSION)),
	        reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

#ifndef NDEBUG
	enableGlDebugOutput();
#endif
	SDL_GL_SetSwapInterval(1); // vsync

	const glm::vec3 clearColor{0.0f, 0.0f, 0.0f};

	std::filesystem::path cwd = std::filesystem::current_path();
	std::cout << cwd.string() << '\n';

	VertexArray emptyVao;
	std::string vertSrc = util::readFile("assets/shaders/screenTriangle.vert");
	std::string fragSrc = util::readFile("assets/shaders/test.frag");
	Shader shader = Shader(vertSrc, fragSrc);

	bool running = true;
	while (running) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_EVENT_QUIT:
				running = false;
				break;
			case SDL_EVENT_KEY_DOWN:
				if (event.key.key == SDLK_ESCAPE) {
					running = false;
				}
				break;
			default:
				break;
			}
		}

		int width = 0;
		int height = 0;
		SDL_GetWindowSizeInPixels(window, &width, &height);
		glViewport(0, 0, width, height);
		glClearColor(clearColor.r, clearColor.g, clearColor.b, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		shader.use();
		emptyVao.drawArrays(3);

		SDL_GL_SwapWindow(window);
	}

	SDL_GL_DestroyContext(context);
	SDL_DestroyWindow(window);
	SDL_Quit();

	shutdownPhysics();
	return 0;
}
