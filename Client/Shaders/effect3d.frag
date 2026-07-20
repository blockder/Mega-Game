#version 460 core

out vec4 FragColor;

in vec3 position;
in vec3 normal;
in vec3 color;
in vec2 texCoord;

uniform vec3 cameraLoc;
uniform sampler2D texUnit;


void main()
{	
	FragColor = texture(texUnit, texCoord) * vec4(color * 2.0f, 1.0f);
}