#version 460 core

out vec4 FragColor;


in vec2 texCoord;
in vec3 color;
in float opacity;

uniform sampler2D texUnit;



void main()
{	
	
	if(opacity < 0.1 || texture(texUnit, texCoord).w < 0.1)
		discard;

	FragColor = texture(texUnit, texCoord) * vec4(color, opacity);


}