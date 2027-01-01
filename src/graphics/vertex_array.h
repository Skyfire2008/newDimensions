#pragma once

#include "buffer.h"

#include <glad/gl.h>

#include <cstddef>

namespace graphics {

/**
 * @brief How an attribute's numbers arrive in the shader.
 */
enum class AttribKind {
	/** Floats stay floats. Data is GL_FLOAT, the shader input is float or vecN. */
	Float,
	/** Integers become floats from 0 to 1 (or -1 to 1 if signed), e.g. colors stored as bytes. */
	Normalized,
	/** Integers stay integers. The shader input is int, uint, ivecN or uvecN. */
	Integer,
};

/**
 * @brief Owns a vertex array object (VAO): it remembers which buffer feeds which shader input,
 * and which index buffer to use.
 *
 * It does not own the buffers. Keep them alive as long as the VAO uses them, for example by
 * putting the buffers and the VertexArray in the same struct, with the VertexArray declared last.
 */
class VertexArray {
public:
	VertexArray();

	// forbid copying and allow moving
	VertexArray(const VertexArray&) = delete;
	VertexArray& operator=(const VertexArray&) = delete;
	VertexArray(VertexArray&& other) noexcept;
	VertexArray& operator=(VertexArray&& other) noexcept;

	~VertexArray();

	/**
	 * @brief Connects one shader input, layout(location = N) in ..., to data in a buffer.
	 *
	 * Call it once per input. Several inputs can read from the same buffer at different offsets.
	 *
	 * @param buffer		a GL_ARRAY_BUFFER holding the data
	 * @param location		the shader input's location N
	 * @param components	numbers per input: 1 for float/uint, 3 for vec3, ...
	 * @param type			type of each number in the buffer, e.g. GL_FLOAT or GL_UNSIGNED_INT
	 * @param kind			how the numbers arrive in the shader, see AttribKind
	 * @param stride		bytes from one vertex (or instance) to the next, usually sizeof(YourStruct);
	 * 						0 means the buffer holds only this input, tightly packed
	 * @param offset		where this input starts inside one vertex, usually offsetof(YourStruct, field)
	 * @param divisor		0: next value for every vertex; 1: next value for every instance
	 * @throws std::invalid_argument if the buffer isn't a GL_ARRAY_BUFFER
	 */
	void setAttribute(const Buffer& buffer, GLuint location, GLint components, GLenum type, AttribKind kind,
	                  GLsizei stride, std::size_t offset, GLuint divisor = 0);

	/**
	 * @brief Sets the index buffer that drawIndexed() uses.
	 *
	 * @param buffer	a GL_ELEMENT_ARRAY_BUFFER
	 * @param indexType	type of one index: GL_UNSIGNED_SHORT (up to 65535 vertices) or GL_UNSIGNED_INT
	 * @param count		number of indices to draw
	 * @throws std::invalid_argument if the buffer isn't a GL_ELEMENT_ARRAY_BUFFER
	 */
	void setIndexBuffer(const Buffer& buffer, GLenum indexType, GLsizei count);

	/**
	 * @brief Draws using the index buffer.
	 *
	 * @param instanceCount	how many instances to draw; inputs with divisor 1 advance once per instance
	 * @param mode			GL_TRIANGLES, GL_LINES, ...
	 * @throws std::logic_error if no index buffer was set
	 */
	void drawIndexed(GLsizei instanceCount = 1, GLenum mode = GL_TRIANGLES) const;

	/**
	 * @brief Draws vertices 0 to vertexCount - 1 in order, without an index buffer.
	 *
	 * Also works with no attributes at all, when the vertex shader builds positions from gl_VertexID
	 * (e.g. the full-screen triangle).
	 *
	 * @param vertexCount	number of vertices
	 * @param instanceCount	how many instances to draw
	 * @param mode			GL_TRIANGLES, GL_LINES, ...
	 */
	void drawArrays(GLsizei vertexCount, GLsizei instanceCount = 1, GLenum mode = GL_TRIANGLES) const;

	GLuint getId() const { return id; }

private:
	GLuint id = 0;
	GLenum indexType = GL_NONE;
	GLsizei indexCount = 0;
};

} // namespace graphics
