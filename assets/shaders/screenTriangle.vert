#version 330 core

//stupid shader validator
#ifdef GL_SPIRV
#extension GL_ARB_separate_shader_objects : enable
#define LOC(n) layout(location = n)
#else
#define LOC(n)
#endif

LOC(0) out vec2 texCoords;

void main(){
	// IDs 0,1,2 -> uv (0,0), (2,0), (0,2)
	texCoords = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2);
	gl_Position = vec4(texCoords * 2.0 - 1.0, 0.0, 1.0); // (-1,-1), (3,-1), (-1,3)
}