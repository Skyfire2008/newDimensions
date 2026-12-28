#include "gl_debug.h"

#include <glad/gl.h>

#include <SDL3/SDL_log.h>

namespace {

void GLAD_API_PTR logGlMessage(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length,
                               const GLchar* message, const void* userParam) {
	(void)source;
	(void)id;
	(void)length;
	(void)userParam;

	if (severity == GL_DEBUG_SEVERITY_NOTIFICATION) {
		return;
	}
	const SDL_LogPriority priority = type == GL_DEBUG_TYPE_ERROR ? SDL_LOG_PRIORITY_ERROR : SDL_LOG_PRIORITY_WARN;
	SDL_LogMessage(SDL_LOG_CATEGORY_RENDER, priority, "OpenGL: %s", message);
}

} // namespace

void enableGlDebugOutput() {
	if (!GLAD_GL_VERSION_4_3 && !GLAD_GL_KHR_debug) {
		return;
	}
	glEnable(GL_DEBUG_OUTPUT);
	glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // report the error inside the call that caused it
	glDebugMessageCallback(logGlMessage, nullptr);
}
