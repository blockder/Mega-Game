#pragma once
#include<glad/glad.h>
#include<GLFW/glfw3.h>

class Framebuffer
{
public:
	GLuint framebuffer;
	GLuint texture;
	GLuint rbo;

	Framebuffer() = default;
	Framebuffer(int screenWidth, int screenHeight);


};