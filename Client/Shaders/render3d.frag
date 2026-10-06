#version 460 core

out vec4 FragColor;

in vec3 position;
in vec3 normal;
in vec2 texCoord;

uniform vec3 color;
uniform vec3 cameraLoc;
uniform sampler2D texUnit;
uniform float opacity;


void main()
{	
	if(opacity < 0.1 || texture(texUnit, texCoord).w < 0.1)
		discard;

	float light = dot(normal, vec3(0,1,0));
	light += 0.2f;
	FragColor = texture(texUnit, texCoord) * vec4(color * light, opacity);
}