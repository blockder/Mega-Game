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
	float light = 1.0f;
	light *= dot(normal, vec3(0,1,0));
	FragColor = texture(texUnit, texCoord) * vec4(color * (light + 0.1f)*1.2f, 1.0f);
}