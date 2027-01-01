#include "shader.h"
#include <stdexcept>

#include <SDL3/SDL_log.h>

namespace graphics {

GLuint Shader::loadShader(GLenum type, const std::string& src) {
	GLuint shader = glCreateShader(type);
	const char* c_str = src.c_str();
	glShaderSource(shader, 1, &c_str, nullptr);
	glCompileShader(shader);

	GLint status = GL_FALSE;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
	if (!status) {
		// if compilation failed, fetch info log
		GLint length = 0;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
		std::string log(length, '\0');
		glGetShaderInfoLog(shader, length, nullptr, log.data());
		log.resize(length > 0 ? length - 1 : 0);
		SDL_LogError(SDL_LOG_CATEGORY_RENDER, "Shader compilation failed:\n%s\n", log.data());

		// cleanup
		glDeleteShader(shader);
		throw std::runtime_error("Shader compilation failed!");
	}

	return shader;
}

Shader::Shader(const std::string& vertSrc, const std::string& fragSrc) {
	GLuint vertShader = loadShader(GL_VERTEX_SHADER, vertSrc);
	GLuint fragShader;

	// if fragment shader fails to compile, remove vertex shader
	try {
		fragShader = loadShader(GL_FRAGMENT_SHADER, fragSrc);
	} catch (...) {
		glDeleteShader(vertShader);
		throw;
	}

	program = glCreateProgram();
	glAttachShader(program, vertShader);
	glAttachShader(program, fragShader);
	glLinkProgram(program);
	glDeleteShader(vertShader);
	glDeleteShader(fragShader);

	GLint status = GL_FALSE;
	glGetProgramiv(program, GL_LINK_STATUS, &status);
	if (!status) {
		// if linking failed, fetch info log
		GLint length = 0;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
		std::string log(length, '\0');
		glGetProgramInfoLog(program, length, nullptr, log.data());
		log.resize(length > 0 ? length - 1 : 0);
		SDL_LogError(SDL_LOG_CATEGORY_RENDER, "Shader linking failed:\n%s\n", log.data());

		// cleanup
		glDeleteProgram(program);
		throw std::runtime_error("Shader linking failed!");
	}
}

void Shader::use() { glUseProgram(program); }

Shader::~Shader() { glDeleteProgram(program); }

} // namespace graphics