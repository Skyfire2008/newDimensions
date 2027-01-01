#pragma once

#include <glad/gl.h>
#include <string>

#include <utility>

namespace graphics {

struct Shader {
	GLuint program;

	static GLuint loadShader(GLenum type, const std::string& src);

	Shader(const std::string& vertSrc, const std::string& fragSrc);

	void use();

	// forbid copying and allow moving
	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;
	Shader(Shader&& other) noexcept : program(std::exchange(other.program, 0)) {}
	Shader& operator=(Shader&& other) noexcept {
		std::swap(program, other.program);
		return *this;
	}

	~Shader();
};
} // namespace graphics