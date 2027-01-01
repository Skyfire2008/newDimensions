#pragma once

#include <glad/gl.h>

#include <ranges>
#include <type_traits>

namespace graphics {

/**
 * @brief Owns one OpenGL buffer: a block of GPU memory without a format of its own.
 *
 * What the bytes mean (vertex positions, per-instance data, indices) is decided by whoever
 * reads them, e.g. VertexArray::setAttribute(). Move-only, like Shader and Texture.
 */
class Buffer {
public:
	/**
	 * @brief Creates a buffer and copies data into it.
	 *
	 * @param target	GL_ARRAY_BUFFER for vertex or instance data, GL_ELEMENT_ARRAY_BUFFER for indices
	 * @param data		bytes to copy, or nullptr to only reserve the memory
	 * @param dataSize	size in bytes
	 * @param usage		GL_STATIC_DRAW if written once, GL_DYNAMIC_DRAW if updated often (e.g. every frame)
	 */
	Buffer(GLenum target, const void* data, GLsizeiptr dataSize, GLenum usage);

	/**
	 * @brief Creates a buffer from a std::vector, std::array or plain array.
	 *
	 * Only the array's address and byte size are passed on, nothing is copied here.
	 * The one copy happens when OpenGL moves the data to the GPU.
	 */
	template <std::ranges::contiguous_range Range>
	Buffer(GLenum target, const Range& data, GLenum usage)
		: Buffer(target, std::ranges::data(data), byteSize(data), usage) {}

	// forbid copying and allow moving
	Buffer(const Buffer&) = delete;
	Buffer& operator=(const Buffer&) = delete;
	Buffer(Buffer&& other) noexcept;
	Buffer& operator=(Buffer&& other) noexcept;

	~Buffer();

	/**
	 * @brief Overwrites part of the buffer. The buffer's size doesn't change.
	 *
	 * @param offset	where to start writing, in bytes from the start of the buffer
	 * @param data		bytes to copy
	 * @param dataSize	number of bytes to copy
	 * @throws std::out_of_range if the range doesn't fit inside the buffer
	 */
	void update(GLintptr offset, const void* data, GLsizeiptr dataSize);

	/**
	 * @brief Overwrites part of the buffer with the contents of a std::vector, std::array or plain array.
	 *
	 * @param offset	where to start writing, in bytes from the start of the buffer
	 * @param data		elements to copy
	 */
	template <std::ranges::contiguous_range Range> void update(GLintptr offset, const Range& data) {
		update(offset, std::ranges::data(data), byteSize(data));
	}

	GLuint getId() const { return id; }
	GLenum getTarget() const { return target; }
	GLsizeiptr getSize() const { return size; }

private:
	/**
	 * @brief Size of an array's contents in bytes: number of elements times the size of one element.
	 */
	template <std::ranges::contiguous_range Range> static GLsizeiptr byteSize(const Range& data) {
		using Element = std::ranges::range_value_t<Range>;
		// Only plain data (numbers, glm vectors, structs of those) can be copied to the GPU byte by byte.
		static_assert(std::is_trivially_copyable_v<Element>, "Buffer data must be plain data, no pointers or strings");
		return static_cast<GLsizeiptr>(std::ranges::size(data) * sizeof(Element));
	}

	/**
	 * @brief Binds the buffer to its target so its contents can be written. See buffer.cpp.
	 */
	void bindForUpload() const;

	GLuint id = 0;
	GLenum target = GL_ARRAY_BUFFER;
	GLsizeiptr size = 0;
};

} // namespace graphics
