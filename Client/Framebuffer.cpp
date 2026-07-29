#include"Framebuffer.h"
#include<iostream>

Framebuffer::Framebuffer(int screenWidth, int screenHeight)
{
	//create fbo
	glCreateFramebuffers(1, &framebuffer);

	//create texture
	glCreateTextures(GL_TEXTURE_2D, 1, &texture);
	glTextureStorage2D(texture, 1, GL_RGB8, screenWidth, screenHeight);
	glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	//create render buffer (depth and stencil)
	glCreateRenderbuffers(1, &rbo);
	glNamedRenderbufferStorage(rbo, GL_DEPTH24_STENCIL8, screenWidth, screenHeight);

	//attach texture
	glNamedFramebufferTexture(framebuffer, GL_COLOR_ATTACHMENT0, texture, 0);

	//attach render buffer object
	glNamedFramebufferRenderbuffer(framebuffer, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
	
	//check if worked
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		std::cout << "couldn't create framebuffer" << std::endl;
}