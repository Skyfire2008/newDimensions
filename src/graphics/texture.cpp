#include "texture.h"

#include <stdexcept>

namespace graphics {

GLenum Texture::getType(GLenum internalFormat) {
	switch (internalFormat) {
	// 8-bit normalized
	case GL_R8:
	case GL_RG8:
	case GL_RGB8:
	case GL_RGBA8:
	case GL_SRGB8:
	case GL_SRGB8_ALPHA8:
		return GL_UNSIGNED_BYTE;
	case GL_R8_SNORM:
	case GL_RG8_SNORM:
	case GL_RGB8_SNORM:
	case GL_RGBA8_SNORM:
		return GL_BYTE;

	// 16-bit normalized (desktop GL; on ES needs EXT_texture_norm16)
	case GL_R16:
	case GL_RG16:
	case GL_RGB16:
	case GL_RGBA16:
		return GL_UNSIGNED_SHORT;
	case GL_R16_SNORM:
	case GL_RG16_SNORM:
	case GL_RGB16_SNORM:
	case GL_RGBA16_SNORM:
		return GL_SHORT;

	// 32-bit float
	case GL_R32F:
	case GL_RG32F:
	case GL_RGB32F:
	case GL_RGBA32F:
		return GL_FLOAT;

	// Integer: type follows bit size and signedness
	case GL_R8UI:
	case GL_RG8UI:
	case GL_RGB8UI:
	case GL_RGBA8UI:
		return GL_UNSIGNED_BYTE;
	case GL_R8I:
	case GL_RG8I:
	case GL_RGB8I:
	case GL_RGBA8I:
		return GL_BYTE;
	case GL_R16UI:
	case GL_RG16UI:
	case GL_RGB16UI:
	case GL_RGBA16UI:
		return GL_UNSIGNED_SHORT;
	case GL_R16I:
	case GL_RG16I:
	case GL_RGB16I:
	case GL_RGBA16I:
		return GL_SHORT;
	case GL_R32UI:
	case GL_RG32UI:
	case GL_RGB32UI:
	case GL_RGBA32UI:
		return GL_UNSIGNED_INT;
	case GL_R32I:
	case GL_RG32I:
	case GL_RGB32I:
	case GL_RGBA32I:
		return GL_INT;

	// Packed
	case GL_RGB10_A2:
	case GL_RGB10_A2UI:
		return GL_UNSIGNED_INT_2_10_10_10_REV;

	// Ambiguous: more than one type is valid
	case GL_R16F:
	case GL_RG16F:
	case GL_RGB16F:
	case GL_RGBA16F:
		// GL_HALF_FLOAT, or GL_FLOAT (converted to half on upload)
	case GL_R11F_G11F_B10F:
		// GL_UNSIGNED_INT_10F_11F_11F_REV, GL_HALF_FLOAT or GL_FLOAT
	case GL_RGB9_E5:
		// GL_UNSIGNED_INT_5_9_9_9_REV, GL_HALF_FLOAT or GL_FLOAT
	case GL_RGBA4:
		// GL_UNSIGNED_SHORT_4_4_4_4 or GL_UNSIGNED_BYTE
	case GL_RGB5_A1:
		// GL_UNSIGNED_SHORT_5_5_5_1, GL_UNSIGNED_INT_2_10_10_10_REV or GL_UNSIGNED_BYTE
	default:
		return GL_NONE;
	}
}

GLenum Texture::getFormat(GLenum internalFormat) {
	switch (internalFormat) {
	case GL_R8:
	case GL_R8_SNORM:
	case GL_R16:
	case GL_R16_SNORM:
	case GL_R16F:
	case GL_R32F:
		return GL_RED;
	case GL_R8UI:
	case GL_R8I:
	case GL_R16UI:
	case GL_R16I:
	case GL_R32UI:
	case GL_R32I:
		return GL_RED_INTEGER;
	case GL_RG8:
	case GL_RG8_SNORM:
	case GL_RG16:
	case GL_RG16_SNORM:
	case GL_RG16F:
	case GL_RG32F:
		return GL_RG;
	case GL_RG8UI:
	case GL_RG8I:
	case GL_RG16UI:
	case GL_RG16I:
	case GL_RG32UI:
	case GL_RG32I:
		return GL_RG_INTEGER;
	case GL_RGB8:
	case GL_RGB8_SNORM:
	case GL_SRGB8:
	case GL_RGB16F:
	case GL_RGB32F:
	case GL_R11F_G11F_B10F:
	case GL_RGB9_E5:
		return GL_RGB;
	case GL_RGB8UI:
	case GL_RGB8I:
	case GL_RGB16UI:
	case GL_RGB16I:
	case GL_RGB32UI:
	case GL_RGB32I:
		return GL_RGB_INTEGER;
	case GL_RGBA8:
	case GL_RGBA8_SNORM:
	case GL_SRGB8_ALPHA8:
	case GL_RGBA16:
	case GL_RGBA16F:
	case GL_RGBA32F:
	case GL_RGB10_A2:
		return GL_RGBA;
	case GL_RGBA8UI:
	case GL_RGBA8I:
	case GL_RGBA16UI:
	case GL_RGBA16I:
	case GL_RGBA32UI:
	case GL_RGBA32I:
	case GL_RGB10_A2UI:
		return GL_RGBA_INTEGER;
	default:
		return GL_NONE; // some kind of special case
	}
}

Texture::Texture(const TexDef& def) : def(def) {

	glGenTextures(1, &id);
	glBindTexture(def.type, id);
	glTexParameteri(def.type, GL_TEXTURE_WRAP_S, def.wrapS);
	glTexParameteri(def.type, GL_TEXTURE_WRAP_T, def.wrapT);
	if (def.type == GL_TEXTURE_3D) {
		glTexParameteri(def.type, GL_TEXTURE_WRAP_R, def.wrapR);
	}
	glTexParameteri(def.type, GL_TEXTURE_MIN_FILTER, def.minFilter);
	glTexParameteri(def.type, GL_TEXTURE_MAG_FILTER, def.magFilter);

	switch (def.type) {
	case GL_TEXTURE_2D:
		glTexStorage2D(def.type, def.mipLevels, def.internalFormat, def.width, def.height);
		break;
	case GL_TEXTURE_3D:
		glTexStorage3D(def.type, def.mipLevels, def.internalFormat, def.width, def.height, def.depth);
		break;
	default:
		glDeleteTextures(1, &id);
		throw std::runtime_error("Only GL_TEXTURE_2D and GL_TEXTURE_3D are implemented for now");
	}

	glBindTexture(def.type, 0);
}

void Texture::use(unsigned int slot) {
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(def.type, id);
}

void Texture::prepareUpload(GLenum expectedType, GLenum& format, GLenum& type) {
	if (def.type != expectedType) {
		throw std::runtime_error("Upload function doesn't match the texture type");
	}
	if (format == GL_NONE) {
		format = getFormat(def.internalFormat);
	}
	if (type == GL_NONE) {
		type = getType(def.internalFormat);
	}
	if (format == GL_NONE || type == GL_NONE) {
		throw std::runtime_error("Can't deduce format or type, pass them explicitly");
	}
}

void Texture::load2dData(const void* data, GLenum format, GLenum type) {
	glBindTexture(def.type, id);

	prepareUpload(GL_TEXTURE_2D, format, type);

	glTexSubImage2D(def.type, 0, 0, 0, def.width, def.height, format, type, data);
	if (def.mipLevels > 1) {
		glGenerateMipmap(def.type);
	}
	glBindTexture(def.type, 0);
}

void Texture::load2dChunk(const void* data, glm::ivec2 offset, glm::ivec2 dims, int mipLevel, GLenum format,
                          GLenum type) {
	glBindTexture(def.type, id);

	prepareUpload(GL_TEXTURE_2D, format, type);

	glTexSubImage2D(def.type, mipLevel, offset.x, offset.y, dims.x, dims.y, format, type, data);
	glBindTexture(def.type, 0);
}

void Texture::load3dData(const void* data, GLenum format, GLenum type) {
	glBindTexture(def.type, id);

	prepareUpload(GL_TEXTURE_3D, format, type);

	glTexSubImage3D(def.type, 0, 0, 0, 0, def.width, def.height, def.depth, format, type, data);
	if (def.mipLevels > 1) {
		glGenerateMipmap(def.type);
	}
	glBindTexture(def.type, 0);
}

void Texture::load3dChunk(const void* data, glm::ivec3 offset, glm::ivec3 dims, int mipLevel, GLenum format,
                          GLenum type) {
	glBindTexture(def.type, id);

	prepareUpload(GL_TEXTURE_3D, format, type);

	glTexSubImage3D(def.type, mipLevel, offset.x, offset.y, offset.z, dims.x, dims.y, dims.z, format, type, data);
	glBindTexture(def.type, 0);
}

Texture::~Texture() { glDeleteTextures(1, &id); }
} // namespace graphics