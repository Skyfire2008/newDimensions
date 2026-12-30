#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <utility>

namespace graphics {

struct TexDef {
	/** Texture type, e.g. 2d, 3d, cube map, etc.  */
	GLenum type = GL_TEXTURE_2D;
	GLsizei width = 1;
	GLsizei height = 1;
	GLsizei depth = 1;
	GLsizei mipLevels = 1;
	GLenum wrapS = GL_REPEAT;
	GLenum wrapT = GL_REPEAT;
	GLenum wrapR = GL_REPEAT;
	GLenum internalFormat = GL_RGBA8;
	GLenum minFilter = GL_LINEAR;
	GLenum magFilter = GL_LINEAR;
};

struct Texture {
	static GLenum getType(GLenum internalFormat);

	static GLenum getFormat(GLenum internalFormat);

	explicit Texture(const TexDef& def);

	// forbid copying and allow moving
	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;
	Texture(Texture&& other) noexcept : id(std::exchange(other.id, 0)), def(other.def) {}
	Texture& operator=(Texture&& other) noexcept {
		std::swap(id, other.id);
		def = other.def;
		return *this;
	}

	void use(unsigned int slot);

	void load2dData(const void* data, GLenum format = GL_NONE, GLenum type = GL_NONE);

	void load2dChunk(const void* data, glm::ivec2 offset, glm::ivec2 dims, int mipLevel = 0, GLenum format = GL_NONE,
	                 GLenum type = GL_NONE);

	void load3dData(const void* data, GLenum format = GL_NONE, GLenum type = GL_NONE);

	void load3dChunk(const void* data, glm::ivec3 offset, glm::ivec3 dims, int mipLevel = 0, GLenum format = GL_NONE,
	                 GLenum type = GL_NONE);

	~Texture();

private:
	GLuint id = 0;
	TexDef def;
	/**
	 * @brief Helper function that checks the texture type and fetches the default format and type if they were not
	 * specified
	 *
	 * @param expectedType 		GL_TEXTURE_2D or GL_TEXTURE_3D, others not supported
	 * @param[in, out] format 	texture format for glTexSubImage
	 * @param[in, out] type 	texture type for glTexSubImage
	 */
	void prepareUpload(GLenum expectedType, GLenum& format, GLenum& type);
};
} // namespace graphics