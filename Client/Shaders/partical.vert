#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTex;



out vec2 texCoord;


uniform mat4 rotation;
uniform mat4 movement;
uniform mat4 scale;
uniform mat4 view;
uniform mat4 projection;
uniform bool faceCamera;



void main()
{
	texCoord = aTex;
	//not face camera
    if(!faceCamera)
    {
        gl_Position = projection * view * movement * rotation * scale * vec4(aPos, 1.0f);
    }
    else
    {
        //face camera
        vec4 centerView = view * movement[3];
        gl_Position =  projection * (rotation * scale * vec4(aPos, 1.0f) + centerView);
    }
	

}