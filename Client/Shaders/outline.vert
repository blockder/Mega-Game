#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;



uniform mat4 rotation;
uniform mat4 movement;
uniform mat4 scale;
uniform mat4 camera;
uniform float thickness;

void main()
{
	gl_Position =  camera * movement * rotation * scale * vec4(aPos * thickness, 1.0f);
}