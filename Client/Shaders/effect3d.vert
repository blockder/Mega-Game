#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aTex;

out vec3 position;
out vec3 normal;
out vec3 color;
out vec2 texCoord;


uniform mat4 rotation;
uniform mat4 movement;
uniform mat4 scale;
uniform mat4 camera;

void main()
{
	position = vec3(movement * rotation * scale * vec4(aPos, 1.0f));
	normal = vec3(rotation * vec4(aNormal, 1.0f));
	color = aColor;
	texCoord = aTex;
	gl_Position =  camera * vec4(position, 1.0f);
}