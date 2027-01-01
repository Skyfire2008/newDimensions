#version 330 core

//stupid shader validator
#ifdef GL_SPIRV
#extension GL_ARB_separate_shader_objects : enable
#define LOC(n) layout(location = n)
#else
#define LOC(n)
#endif

LOC(0) in vec2 texCoords;

LOC(0) out vec4 fragColor;

void main(){
	fragColor =vec4(1.0, texCoords, 1.0);
}