#version 460 core

out vec4 FragColor;


in vec3 texCoord;

uniform vec3 color;
uniform samplerCube texUnit;
uniform float opacity;


void main()
{	
	if(opacity < 0.1 || texture(texUnit, texCoord).w < 0.1)
		discard;

	FragColor = texture(texUnit, texCoord) * vec4(color , opacity);
}