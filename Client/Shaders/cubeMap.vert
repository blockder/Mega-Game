#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 2) in vec3 aColor;


out vec3 color;
out vec3 texCoord;


uniform mat4 rotation;
uniform mat4 movement;
uniform mat4 scale;
uniform mat4 camera;

void main()
{
	gl_Position = camera * movement * rotation * scale * vec4(aPos, 1.0f);
	color = aColor;
	texCoord = vec3(aPos.x, aPos.y, -aPos.z);
}