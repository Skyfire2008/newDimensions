#include "vertex_array.h"

#include <stdexcept>
#include <utility>

namespace graphics {

VertexArray::VertexArray() { glGenVertexArrays(1, &id); }

VertexArray::VertexArray(VertexArray&& other) noexcept
	: id(std::exchange(other.id, 0)), indexType(other.indexType), indexCount(other.indexCount) {}

VertexArray& VertexArray::operator=(VertexArray&& other) noexcept {
	std::swap(id, other.id);
	std::swap(indexType, other.indexType);
	std::swap(indexCount, other.indexCount);
	return *this;
}

VertexArray::~VertexArray() {
	glDeleteVertexArrays(1, &id); // id 0 (moved-from) is ignored by OpenGL
}

void VertexArray::setAttribute(const Buffer& buffer, GLuint location, GLint components, GLenum type, AttribKind kind,
                               GLsizei stride, std::size_t offset, GLuint divisor) {
	if (buffer.getTarget() != GL_ARRAY_BUFFER) {
		throw std::invalid_argument("VertexArray::setAttribute: the buffer must be a GL_ARRAY_BUFFER");
	}

	glBindVertexArray(id);
	// glVertexAttrib*Pointer reads from whatever is bound to GL_ARRAY_BUFFER right now,
	// and the VAO remembers that buffer for this location.
	glBindBuffer(GL_ARRAY_BUFFER, buffer.getId());
	glEnableVertexAttribArray(location);

	// OpenGL takes the byte offset disguised as a pointer, a leftover from before buffers existed.
	const void* offsetPointer = reinterpret_cast<const void*>(offset);
	switch (kind) {
	case AttribKind::Float:
		glVertexAttribPointer(location, components, type, GL_FALSE, stride, offsetPointer);
		break;
	case AttribKind::Normalized:
		glVertexAttribPointer(location, components, type, GL_TRUE, stride, offsetPointer);
		break;
	case AttribKind::Integer:
		// The "I" version keeps integers as integers instead of converting them to float.
		glVertexAttribIPointer(location, components, type, stride, offsetPointer);
		break;
	}
	glVertexAttribDivisor(location, divisor);

	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0); // safe: the VAO already remembered the buffer
}

void VertexArray::setIndexBuffer(const Buffer& buffer, GLenum indexType, GLsizei count) {
	if (buffer.getTarget() != GL_ELEMENT_ARRAY_BUFFER) {
		throw std::invalid_argument("VertexArray::setIndexBuffer: the buffer must be a GL_ELEMENT_ARRAY_BUFFER");
	}

	glBindVertexArray(id);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer.getId()); // stored inside the VAO
	// Unbind the VAO, but not the index buffer: unbinding it while the VAO is bound would remove it from the VAO.
	glBindVertexArray(0);

	this->indexType = indexType;
	this->indexCount = count;
}

void VertexArray::drawIndexed(GLsizei instanceCount, GLenum mode) const {
	if (indexType == GL_NONE) {
		throw std::logic_error("VertexArray::drawIndexed: no index buffer was set");
	}
	glBindVertexArray(id);
	glDrawElementsInstanced(mode, indexCount, indexType, nullptr, instanceCount);
	glBindVertexArray(0);
}

void VertexArray::drawArrays(GLsizei vertexCount, GLsizei instanceCount, GLenum mode) const {
	glBindVertexArray(id);
	glDrawArraysInstanced(mode, 0, vertexCount, instanceCount);
	glBindVertexArray(0);
}

} // namespace graphics
