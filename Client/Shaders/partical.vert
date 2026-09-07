#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTex;

layout (location = 3) in vec3 center;
layout (location = 4) in mat4 rotation;
layout (location = 8) in vec3 aColor;
layout (location = 9) in vec2 UVOffset;
layout (location = 10) in float aScale;
layout (location = 11) in float aOpacity;




out vec2 texCoord;
out vec3 color;
out float opacity;


uniform float UVScale;
uniform bool faceCamera;
uniform mat4 view;
uniform mat4 projection;




void main()
{
	texCoord = aTex * UVScale + UVOffset;
    color = aColor;
    opacity = aOpacity;
 
   
    mat4 movement = mat4(1.0);
    movement[3] = vec4(center, 1.0);
    mat4 scale = mat4(aScale);
    scale[3].w = 1.0;


    vec4 viewSpace = vec4(0,0,0,1);
    if(!faceCamera)
    {
        //not face camera
        viewSpace = view * movement * rotation * scale * vec4(aPos, 1.0f);
    }
    else
    {
        //face camera
        vec4 centerView = view * vec4(center, 1.0);
        viewSpace = rotation * scale * vec4(aPos, 1.0f) + centerView;
    }
    gl_Position = projection * viewSpace;
  
   
}