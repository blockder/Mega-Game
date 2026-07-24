#version 460 core

out vec4 FragColor;

in vec3 position;
in vec3 normal;
in vec3 color;
in vec2 texCoord;

uniform vec3 cameraLoc;
uniform sampler2D texUnit;
uniform float opacity;


void main()
{	
	if(opacity < 0.1 || texture(texUnit, texCoord).w < 0.1)
		discard;

	FragColor = texture(texUnit, texCoord) * vec4(color * 2.0f, opacity);
}