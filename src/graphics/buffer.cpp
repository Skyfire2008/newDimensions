#include "buffer.h"

#include <stdexcept>
#include <utility>

namespace graphics {

Buffer::Buffer(GLenum target, const void* data, GLsizeiptr dataSize, GLenum usage) : target(target), size(dataSize) {
	glGenBuffers(1, &id);
	bindForUpload();
	// Reserves dataSize bytes on the GPU and copies data into them (if data isn't nullptr).
	glBufferData(target, dataSize, data, usage);
	glBindBuffer(target, 0);
}

Buffer::Buffer(Buffer&& other) noexcept
	: id(std::exchange(other.id, 0)), target(other.target), size(std::exchange(other.size, 0)) {}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
	// The old buffer ends up in other and is deleted when other is destroyed.
	std::swap(id, other.id);
	std::swap(target, other.target);
	std::swap(size, other.size);
	return *this;
}

Buffer::~Buffer() {
	glDeleteBuffers(1, &id); // id 0 (moved-from) is ignored by OpenGL
}

void Buffer::update(GLintptr offset, const void* data, GLsizeiptr dataSize) {
	if (offset < 0 || dataSize < 0 || offset + dataSize > size) {
		throw std::out_of_range("Buffer::update: the range doesn't fit inside the buffer");
	}
	bindForUpload();
	glBufferSubData(target, offset, dataSize, data);
	glBindBuffer(target, 0);
}

void Buffer::bindForUpload() const {
	// Index buffers are special: which index buffer is bound is stored inside the currently
	// bound vertex array. Binding one while some vertex array is bound would silently replace
	// that vertex array's index buffer, so unbind any vertex array first.
	// Vertex buffers (GL_ARRAY_BUFFER) don't have this problem.
	if (target == GL_ELEMENT_ARRAY_BUFFER) {
		glBindVertexArray(0);
	}
	glBindBuffer(target, id);
}

} // namespace graphics
